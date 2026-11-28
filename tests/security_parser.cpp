// Deliberately include the implementation in the test translation unit
// to exercise private parsers without exporting production-only APIs.
#include "../src/calendar/calendar_service.cpp"
#include <cassert>
int main() {
    using namespace segah;
    std::wstring out;
    assert(Utf8ToWide("abc", out) && out == L"abc");
    assert(!Utf8ToWide("\xc0\x80", out));
    assert(!Utf8ToWide("\xed\xa0\x80", out));
    assert(!Utf8ToWide("\xf4\x90\x80\x80", out));
    assert(DecodeEntities(L"&#65;") == L"A");
    assert(DecodeEntities(L"&#9999999999;") == L"&#9999999999;");
    assert(DecodeEntities(L"&#xFFFFFFFF;") == L"&#xFFFFFFFF;");
    assert(HrefOf(L"<a href=\"/today\">") == L"https://www.time.ir/today");
    assert(HrefOf(L"<a href=\"https://evil.example/\">").empty());
    JsonValue root;
    assert(!JsonReader("[[[[[[[[[[0]]]]]]]]]]").Read(root));
    assert(!JsonReader("9999999999999999999999999").Read(root));
    CalendarSnapshot snapshot;
    assert(JsonReader(R"({"jalali":{"year":1405,"month":9,"day":7},"gregorian":{"year":2026,"month":11,"day":28},"hijri":{"year":1448,"month":6,"day":17},"jalaliMonthName":"x","hijriMonthName":"y","holiday":false,"occasions":[{"text":"x","url":"file:///C:/test.exe"}]})").Read(root));
    assert(DecodeSnapshotJson(root,snapshot));
    assert(snapshot.occasions.size()==1 && snapshot.occasions[0].url.empty());
}
