"""Check the mod's expected symbols against the symbols of the installed Windows.

Windhawk resolves every SYMBOL_HOOK entry against the PDB of the module it hooks.
When Windows ships a new taskbar build, some signatures change or disappear and
the corresponding hooks fail, which for this mod ends in Wh_ModInit returning
FALSE - the mod then looks like it does nothing at all.

This tool reads the PDB files that Windhawk already cached (Engine/Symbols, which
mirrors the symbol server content for the installed build), demangles the public
symbols on demand with llvm-undname and reports, per signature the mod asks for,
whether the current build still provides it.

Symbol comparison is tolerant about the decoration noise undname emits (class vs
struct prefixes, calling convention, spacing), because that is not what decides
whether a hook can be found.

Usage:
    python tools/check_symbols.py [--symbols tmp/expected-symbols.json]
        [--llvm <llvm bin dir>] [--symbols-dir <Windhawk Engine/Symbols>]
"""

import json
import os
import re
import subprocess
import sys

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_SYMBOLS_JSON = os.path.join('tmp', 'expected-symbols.json')
DEFAULT_SYMBOLS_DIR = r'C:\ProgramData\Windhawk\Engine\Symbols'
DEFAULT_LLVM_DIR = r'C:\Users\xiaoy\opt\llvm\bin'

MODULES = [
    ('taskbar.dll', 'Taskbar.pdb'),
    ('Taskbar.View.dll', 'Taskbar.View.pdb'),
    ('StartDocked.dll', 'StartDocked.pdb'),
    ('SystemTray.dll', 'SystemTray.pdb'),
    ('SearchUx.UI.dll', 'SearchUx.UI.pdb'),
    ('explorer.exe', 'explorer.pdb'),
]

PUBLIC_LINE = re.compile(r"^\s*\d+\s*\|\s*S_PUB32.*?`(?P<name>[^`]+)`")
DECORATED = re.compile(r'^\?+(?P<member>[^@]+)@')

NORMALISE_DROP = re.compile(
    r'\b(?:class|struct|union|enum)\s+|__cdecl|__stdcall|__thiscall|__fastcall|__vectorcall|\s+')


def normalise(signature):
    signature = signature.strip()
    signature = signature.replace('*', ' * ').replace('&', ' & ')
    signature = NORMALISE_DROP.sub('', signature)
    return re.sub(r'\s+', '', signature)


def newest_pdb(symbols_dir, pdb_name):
    """Windhawk caches several builds; pick the most recently written copy."""
    module_dir = os.path.join(symbols_dir, pdb_name)
    if not os.path.isdir(module_dir):
        return None
    best = None
    for name in os.listdir(module_dir):
        candidate = os.path.join(module_dir, name, pdb_name)
        if os.path.exists(candidate):
            if best is None or os.path.getmtime(candidate) > os.path.getmtime(best):
                best = candidate
    return best


def public_symbols(publics_tool, pdb_path):
    """Decorated public symbol names, indexed by their member name."""
    completed = subprocess.run([publics_tool, 'dump', '--publics', pdb_path],
                               capture_output=True, text=True, encoding='utf-8',
                               errors='replace')
    index = {}
    for line in (completed.stdout or '').split('\n'):
        match = PUBLIC_LINE.match(line)
        if not match:
            continue
        name = match.group('name')
        member_match = DECORATED.match(name)
        member = (member_match.group('member').lstrip('$')
                  if member_match else name)
        index.setdefault(member, []).append(name)
    return index


def member_of(signature):
    body = signature.split('(', 1)[0]
    # Template instantiations put "::" inside the argument list, so split on the
    # last ">::" when it is there, otherwise on the last "::".
    if '>::' in body:
        body = body.split('>::')[-1]
    elif '::' in body:
        body = body.rsplit('::', 1)[-1]
    body = re.sub(r'<.*', '', body).strip()
    return body.split()[-1] if body.split() else ''


def demangle_all(undname, names):
    if not names:
        return {}
    if len(names) > 2000:
        names = names[:2000]
    completed = subprocess.run([undname], input='\n'.join(names),
                               capture_output=True, text=True, encoding='utf-8',
                               errors='replace')
    lines = [line for line in (completed.stdout or '').split('\n') if line.strip()]
    mapping = {}
    pending = None
    for line in lines:
        stripped = line.strip()
        if stripped.startswith('?'):
            pending = stripped
            continue
        if pending is not None:
            mapping[pending] = stripped
            pending = None
    return mapping


def looks_like_symbol(signature):
    if '(' not in signature or ')' not in signature:
        return False
    if signature.lstrip().startswith('<') or 'xmlns' in signature:
        return False
    if '\\' in signature:
        return False
    return True


def main(argv):
    symbols_json = DEFAULT_SYMBOLS_JSON
    llvm_dir = DEFAULT_LLVM_DIR
    symbols_dir = DEFAULT_SYMBOLS_DIR
    index = 0
    while index < len(argv):
        arg = argv[index]
        if arg == '--symbols' and index + 1 < len(argv):
            symbols_json = argv[index + 1]
            index += 2
            continue
        if arg == '--llvm' and index + 1 < len(argv):
            llvm_dir = argv[index + 1]
            index += 2
            continue
        if arg == '--symbols-dir' and index + 1 < len(argv):
            symbols_dir = argv[index + 1]
            index += 2
            continue
        index += 1

    publics_tool = os.path.join(llvm_dir, 'llvm-pdbutil.exe')
    undname = os.path.join(llvm_dir, 'llvm-undname.exe')
    for tool in (publics_tool, undname):
        if not os.path.exists(tool):
            print(f'error: missing tool: {tool}', file=sys.stderr)
            return 2

    if not os.path.isabs(symbols_json):
        symbols_json = os.path.normpath(os.path.join(REPO_ROOT, symbols_json))
    if not os.path.exists(symbols_json):
        print(f'error: missing {symbols_json}; run tools/list_expected_symbols.py '
              f'--json {symbols_json} first', file=sys.stderr)
        return 2

    entries = json.load(open(symbols_json, encoding='utf-8'))
    expected = [e for e in entries if looks_like_symbol(e['symbol'])]
    print(f'{len(expected)} symbol signatures (of {len(entries)} raw literals)')

    available = {}
    for module, pdb_name in MODULES:
        pdb_path = newest_pdb(symbols_dir, pdb_name)
        if not pdb_path:
            print(f'  {module}: no cached PDB')
            continue
        index_by_member = public_symbols(publics_tool, pdb_path)
        names = []
        for entry in expected:
            member = member_of(entry['symbol'])
            names.extend(index_by_member.get(member, []))
        demangled = demangle_all(undname, names)
        available[module] = {normalise(text) for text in demangled.values()}
        print(f'  {module}: {len(index_by_member)} member names, '
              f'{len(demangled)} candidates demangled ({os.path.basename(os.path.dirname(pdb_path))})')

    missing = []
    found_elsewhere = []
    for entry in expected:
        key = normalise(entry['symbol'])
        hit = [module for module, signatures in available.items() if key in signatures]
        if not hit:
            missing.append(entry)
        else:
            entry['modules'] = hit
            found_elsewhere.append(entry)

    print(f'\nfound   : {len(found_elsewhere)}')
    print(f'missing : {len(missing)}')
    for entry in missing:
        scope = entry['symbol'].split('(', 1)[0]
        print(f'  MISSING {entry["file"]}:{entry["line"]}')
        print(f'          {scope[:150]}')

    return 0 if not missing else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv))
