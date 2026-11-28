#pragma once
#include <string>
#include <string_view>

namespace segah {
// Accept only explicit, canonical HTTPS origins and ordinary paths.
// No userinfo, ports, backslashes, embedded NUL or control characters.
inline bool SafeWebUrl(std::wstring_view url) {
    if (url.size() > 4096) return false;
    for (wchar_t c : url) {
        if (c <= 0x20 || c == 0x7f || c == L'\\' ||
            (c >= 0x80 && c <= 0x9f) || (c >= 0x202a && c <= 0x202e) ||
            (c >= 0x2066 && c <= 0x2069)) return false;
    }
    constexpr std::wstring_view origins[] = {
        L"https://www.time.ir", L"https://time.ir"
    };
    for (auto origin : origins) {
        if (url == origin || (url.size() > origin.size() &&
            url.substr(0, origin.size()) == origin &&
            url[origin.size()] == L'/')) return true;
    }
    constexpr std::wstring_view search = L"https://www.google.com/search?q=";
    if (url.substr(0, search.size()) != search) return false;
    for (wchar_t c : url.substr(search.size())) {
        if (!((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
              (c >= L'0' && c <= L'9') || c == L'%' || c == L'+' ||
              c == L'-' || c == L'_' || c == L'.' || c == L'~')) return false;
    }
    return true;
}
inline std::wstring CalendarUrl(std::wstring_view path) {
    std::wstring url;
    if (path.size() > 0 && path.front() == L'/' &&
        (path.size() == 1 || path[1] != L'/')) {
        url = L"https://www.time.ir";
        url += path;
    } else {
        url = path;
    }
    // Calendar data cannot request Google directly; fallback is generated locally.
    if (!SafeWebUrl(url) || url.find(L"https://www.google.com/") == 0) return {};
    return url;
}
}  // namespace segah
