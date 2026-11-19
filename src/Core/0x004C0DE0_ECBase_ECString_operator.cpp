namespace std {
class wstring {
public:
    int compare(unsigned pos, unsigned len, const wchar_t* s, unsigned n);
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
    bool operator==(const ECString& other);
};
}

// FUNCTION: 0x004C0DE0
bool ECBase::ECString::operator==(const ECString& other)
{
    unsigned n = other.unk14;
    const wchar_t* s;
    if (other.capacity18 >= 8)
        s = *(const wchar_t**)&other.data4;
    else
        s = (const wchar_t*)&other.data4;
    int r = ((std::wstring*)this)->compare(0, unk14, s, n);
    return r == 0;
}
