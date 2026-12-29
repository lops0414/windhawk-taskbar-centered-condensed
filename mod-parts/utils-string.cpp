std::vector<std::wstring> SplitAndTrim(const std::optional<std::wstring>& input) {
  std::vector<std::wstring> result;
  if (!input.has_value() || input->empty()) return result;
  std::wstringstream ss(*input);
  std::wstring item;
  while (std::getline(ss, item, L';')) {
    const size_t start = item.find_first_not_of(L" \t");
    if (start == std::wstring::npos) continue;
    const size_t end = item.find_last_not_of(L" \t");
    result.push_back(item.substr(start, end - start + 1));
  }
  return result;
}

std::vector<std::wregex> CompileRegexPatterns(std::vector<std::wstring> const& patterns) {
  std::vector<std::wregex> compiled;
  compiled.reserve(patterns.size());
  for (auto const& pat : patterns) {
    if (pat.empty()) continue;
    try {
      compiled.emplace_back(pat, std::regex_constants::icase | std::regex_constants::optimize);
    } catch (const std::regex_error&) {
    }
  }
  return compiled;
}

bool RegexMatchAny(std::wstring const& haystack, std::vector<std::wregex> const& compiled) {
  if (haystack.empty() || compiled.empty()) return false;
  for (auto const& re : compiled) {
    if (std::regex_search(haystack, re)) return true;
  }
  return false;
}
