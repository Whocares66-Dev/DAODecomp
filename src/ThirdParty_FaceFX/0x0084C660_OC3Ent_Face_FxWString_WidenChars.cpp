namespace OC3Ent { namespace Face {
class FxWString { public: wchar_t* unk0; unsigned int unk4; static wchar_t* __cdecl WidenChars(wchar_t*, const char*, unsigned int); };
} }
extern "C" int __cdecl btowc(int);
// FUNCTION: 0x0084C660
wchar_t* __cdecl OC3Ent::Face::FxWString::WidenChars(wchar_t* dst, const char* src, unsigned int n) {
    unsigned int i = 0;
    if (n <= 0u) goto done;
    do { dst[i] = (wchar_t)btowc((int)src[i]); ++i; } while (i < n);
done:
    return dst;
}

