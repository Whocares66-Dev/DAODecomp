namespace std {
class wstring {
public:
    int compare(unsigned pos, unsigned n, const wchar_t* s, unsigned count);
};
}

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
    bool operator!=(ECString* other);
};
}

// FUNCTION: 0x004C0E50
bool ECBase::ECString::operator!=(ECString* other)
{
    unsigned n = other->unk14;
    const wchar_t* s;
    if (other->capacity18 >= 8)
        s = *(const wchar_t**)&other->data4;
    else
        s = (const wchar_t*)&other->data4;
    return ((std::wstring*)this)->compare(0, unk14, s, n) != 0;
}
