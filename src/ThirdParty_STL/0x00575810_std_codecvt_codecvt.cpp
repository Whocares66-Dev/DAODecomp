#include <locale>
typedef std::codecvt<wchar_t, char, int> Cvt;

// FUNCTION: 0x00575810 std::codecvt<wchar_t,char,int>::codecvt
Cvt* MakeCvt(void* mem, size_t refs)
{
	return new (mem) Cvt(refs);
}
