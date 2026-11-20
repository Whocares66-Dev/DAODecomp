#include <locale>
#include <new>

// FUNCTION: 0x004075F0 std::ctype<wchar_t>::ctype
void make_ctype_wchar(void* p, size_t refs)
{
    new (p) std::ctype<wchar_t>(refs);
}
