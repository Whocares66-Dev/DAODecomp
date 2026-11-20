// Candidate for 0x008E7E82 wcstombs_s. Check: python tools/daocheck.py <this file>

typedef int errno_t;
typedef unsigned int size_t;
typedef void* _locale_t;

// 0x008E7DD1 _wcstombs_s_l: six stack arguments (the caller pushes 0 as the locale), cdecl
errno_t __cdecl _wcstombs_s_l(size_t* _PtNumOfCharConverted, char* _Dst, size_t _DstSizeInBytes,
                              wchar_t* _Src, size_t _MaxCountInBytes, _locale_t _Locale);

// FUNCTION: 0x008E7E82
#pragma optimize("ys", on)
errno_t __cdecl wcstombs_s(size_t* _PtNumOfCharConverted, char* _Dst, size_t _DstSizeInBytes,
                           wchar_t* _Src, size_t _MaxCountInBytes)
{
    return _wcstombs_s_l(_PtNumOfCharConverted, _Dst, _DstSizeInBytes, _Src, _MaxCountInBytes, (_locale_t)0);
}
