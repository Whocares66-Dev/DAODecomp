struct _iobuf;
extern "C" _iobuf* __cdecl _wfsopen(const wchar_t* filename, const wchar_t* mode, int share);

#pragma optimize("s", on)
// FUNCTION: 0x008E70BB
_iobuf* __cdecl fopen(const char* filename, const char* mode)
{
    return _wfsopen((const wchar_t*)filename, (const wchar_t*)mode, 0x40);
}
#pragma optimize("", on)
