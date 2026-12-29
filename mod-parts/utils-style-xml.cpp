// Cached XAML setter reflection: Markup::XamlReader::Load is ~1.5 ms per call, so parsed
// (DependencyProperty, Value) pairs and DependencyProperty lookups are cached on the UI thread
// and released on unload via ClearXamlStyleCache().
struct CachedXamlSetter {
  DependencyProperty property{nullptr};
  winrt::Windows::Foundation::IInspectable value{nullptr};
};

static std::unordered_map<std::wstring, CachedXamlSetter> g_xamlSetterCache;
static std::unordered_map<std::wstring, DependencyProperty> g_xamlDpCache;

void ClearXamlStyleCache() {
  g_xamlSetterCache.clear();
  g_xamlDpCache.clear();
}

std::wstring EscapeXmlAttribute(std::wstring_view data) {
  std::wstring buffer;
  buffer.reserve(data.size());
  for (wchar_t c : data) {
    switch (c) {
      case L'&': buffer.append(L"&amp;"); break;
      case L'\"': buffer.append(L"&quot;"); break;
      case L'<': buffer.append(L"&lt;"); break;
      case L'>': buffer.append(L"&gt;"); break;
      default: buffer.push_back(c); break;
    }
  }
  return buffer;
}

Style GetStyleFromXamlSetters(std::wstring_view type, std::wstring_view xamlStyleSetters,
                              std::wstring& outXaml) {
  std::wstring xaml =
      LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";
  if (auto pos = type.rfind(L'.'); pos != std::wstring_view::npos) {
    xaml += L"\n    xmlns:windhawkstyler=\"using:";
    xaml += EscapeXmlAttribute(type.substr(0, pos));
    xaml += L"\">\n    <Style TargetType=\"windhawkstyler:";
    xaml += EscapeXmlAttribute(type.substr(pos + 1));
    xaml += L"\">\n";
  } else {
    xaml += L">\n    <Style TargetType=\"";
    xaml += EscapeXmlAttribute(type);
    xaml += L"\">\n";
  }
  xaml += xamlStyleSetters;
  xaml += L"    </Style>\n</ResourceDictionary>";
  outXaml = xaml;
  auto resourceDictionary = Markup::XamlReader::Load(xaml).as<ResourceDictionary>();
  auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
  return styleInspectable.as<Style>();
}

void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type,
                                  const std::wstring& propertyName,
                                  const std::wstring& propertyValue, bool isXamlValue) {
  if (!obj) return;
  std::wstring cacheKey;
  cacheKey.reserve(type.size() + propertyName.size() + propertyValue.size() + 4);
  cacheKey += type;
  cacheKey.push_back(L'|');
  cacheKey += propertyName;
  cacheKey.push_back(L'|');
  cacheKey.push_back(isXamlValue ? L'X' : L'S');
  cacheKey.push_back(L'|');
  cacheKey += propertyValue;

  if (auto it = g_xamlSetterCache.find(cacheKey); it != g_xamlSetterCache.end()) {
    try {
      if (it->second.property) {
        obj.SetValue(it->second.property, it->second.value);
      }
    } catch (...) {
    }
    return;
  }

  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    if (isXamlValue) {
      xamlSetter += L">\n    <Setter.Value>\n";
      xamlSetter += propertyValue;
      xamlSetter += L"\n    </Setter.Value>\n</Setter>";
    } else {
      xamlSetter += L" Value=\"";
      xamlSetter += EscapeXmlAttribute(propertyValue);
      xamlSetter += L"\"/>";
    }
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    if (style.Setters().Size() > 0) {
      auto setter = style.Setters().GetAt(0).as<Setter>();
      auto prop = setter.Property();
      auto val = setter.Value();
      // Cache non-brush / brush values alike; brushes in WinRT XAML are shareable across elements.
      g_xamlSetterCache.emplace(std::move(cacheKey), CachedXamlSetter{prop, val});
      g_xamlDpCache.try_emplace(type + L"|" + propertyName, prop);
      obj.SetValue(prop, val);
    }
  } catch (const winrt::hresult_error& ex) {
    Wh_Log(L"Error %08X: %s. Xaml: %s", ex.code(), ex.message().c_str(), outXamlResult.c_str());
  } catch (...) {
    Wh_Log(L"Error setting property %s.%s", type.c_str(), propertyName.c_str());
  }
}

void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type,
                                  const std::wstring& propertyName,
                                  const std::wstring& propertyValue) {
  SetElementPropertyFromString(obj, type, propertyName, propertyValue, false);
}

bool ClearElementPropertyFromString(FrameworkElement obj, const std::wstring& type,
                                    const std::wstring& propertyName, bool isXamlValue) {
  if (!obj) return false;
  const std::wstring dpKey = type + L"|" + propertyName;
  if (auto it = g_xamlDpCache.find(dpKey); it != g_xamlDpCache.end() && it->second) {
    try {
      obj.ClearValue(it->second);
      return true;
    } catch (...) {
      return false;
    }
  }
  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    xamlSetter += isXamlValue
                      ? L"><Setter.Value><SolidColorBrush Color=\"#00000000\"/></Setter.Value></Setter>"
                      : L" Value=\"0\"/>";
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    if (style.Setters().Size() < 1) return false;
    auto property = style.Setters().GetAt(0).as<Setter>().Property();
    g_xamlDpCache.try_emplace(dpKey, property);
    obj.ClearValue(property);
    return true;
  } catch (...) {
    return false;
  }
}
