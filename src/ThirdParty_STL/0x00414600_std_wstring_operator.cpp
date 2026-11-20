namespace std {
class wstring {
public:
    int pad0;
    wchar_t* buffer;
    int pad8[3];
    unsigned mysize;
    unsigned capacity;
    int compare(unsigned pos, unsigned count, const wchar_t* other, unsigned otherCount) const;
    bool operator<(const wstring& other) const;
};
}
// FUNCTION: 0x00414600 std::wstring::operator<
bool std::wstring::operator<(const wstring& other) const
{
    unsigned otherSize = other.mysize;
    const wchar_t* value;
    if (other.capacity >= 8)
        value = other.buffer;
    else
        value = (const wchar_t*)&other.buffer;
    return compare(0, mysize, value, otherSize) < 0;
}



