#include <string>
namespace std {
// FUNCTION: 0x00414930
bool __stdcall operator<(const wstring& a, const wstring& b)
{
    return a.compare(b) < 0;
}
}
