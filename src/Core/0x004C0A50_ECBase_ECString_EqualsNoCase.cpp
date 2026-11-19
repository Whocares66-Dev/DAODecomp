bool __cdecl WideEqualNoCase(const wchar_t* a, const wchar_t* b, unsigned n);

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
    bool EqualsNoCase(ECString* other);
};
}

// FUNCTION: 0x004C0A50
bool ECBase::ECString::EqualsNoCase(ECString* other)
{
    unsigned n = unk14;
    if (n != (unsigned)other->unk14)
        return false;
    const wchar_t* b;
    if (other->capacity18 >= 8)
        b = *(const wchar_t**)&other->data4;
    else
        b = (const wchar_t*)&other->data4;
    const wchar_t* a;
    if (capacity18 >= 8)
        a = *(const wchar_t**)&data4;
    else
        a = (const wchar_t*)&data4;
    return WideEqualNoCase(a, b, n);
}
