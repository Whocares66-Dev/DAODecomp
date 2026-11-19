unsigned long long __cdecl __wcstoui64(const wchar_t* str, wchar_t** end, int radix);

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    unsigned long long ToInt64();
};
}

// FUNCTION: 0x004C0A10
unsigned long long ECBase::ECString::ToInt64()
{
    unsigned cap = capacity18;
    wchar_t* end = (cap >= 8 ? *(wchar_t**)&data4 : (wchar_t*)&data4) + unk14;
    wchar_t* s = cap >= 8 ? *(wchar_t**)&data4 : (wchar_t*)&data4;
    return __wcstoui64(s, &end, 0);
}
