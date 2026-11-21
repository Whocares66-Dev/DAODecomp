// best attempt, score 4 (0 = match), Claude Sonnet (subscription): 0 bytes differ (score 4). NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be declared truthfully: std::wstring is typedef of std::basic_string<wchar_t>, the compiler names it std::basic_string<>::basic_string; bytes identical. Key: explicit __forceinline TokenPath copy ctor (name, BlockA{int[18]}, BlockB{int[9]}, int) plus #pragma inline_depth(1) so the string ctor stays out of line; explicit instantiation template void std::_Construct(TokenPath*, const TokenPath&).
#include <string>
#include <memory>
#pragma inline_depth(1)
namespace SmartData {
struct BlockA { int v[18]; };
struct BlockB { int v[9]; };
struct TokenPath {
    std::wstring name;
    BlockA a;
    BlockB b;
    int c;
    __forceinline TokenPath(const TokenPath& o) : name(o.name), a(o.a), b(o.b), c(o.c) {}
};
}
// FUNCTION: 0x005C6100 std::_Construct<SmartData::TokenPath,SmartData::TokenPath>
template void std::_Construct(SmartData::TokenPath*, const SmartData::TokenPath&);
