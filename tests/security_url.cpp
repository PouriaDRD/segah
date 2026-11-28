#include "../src/safe_url.hpp"
#include <cassert>
int main() {
    using namespace segah;
    assert(SafeWebUrl(L"https://www.time.ir/today"));
    assert(CalendarUrl(L"/today") == L"https://www.time.ir/today");
    assert(SafeWebUrl(L"https://www.google.com/search?q=hello+world"));
    assert(CalendarUrl(L"https://www.google.com/search?q=hello").empty());
    assert(!SafeWebUrl(L"http://www.time.ir/today"));
    assert(!SafeWebUrl(L"https://www.time.ir.example.com/"));
    assert(!SafeWebUrl(L"https://www.time.ir@evil.example/"));
    assert(!SafeWebUrl(L"https://www.time.ir:443/"));
    assert(!SafeWebUrl(L"file:///C:/Windows/System32/cmd.exe"));
    assert(!SafeWebUrl(L"ms-settings:"));
    assert(!SafeWebUrl(L"https://www.time.ir\\evil.example"));
    assert(!SafeWebUrl(L"https://www.time.ir/\nfoo"));
    assert(CalendarUrl(L"//evil.example/").empty());
    assert(!SafeWebUrl(std::wstring(L"https://www.time.ir/\0foo", 24)));
    assert(!SafeWebUrl(L"https://www.google.com/search?q=x&next=y"));
}
