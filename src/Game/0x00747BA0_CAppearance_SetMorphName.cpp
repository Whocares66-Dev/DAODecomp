namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int find(wchar_t c, unsigned int pos) const;
    void operator=(const wstring& other);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    std::wstring Left(unsigned int count) const;
};
}
class CAppearance {
public:
    char pad0[0x1C8];
    std::wstring headMorphName;
    void SetMorphName(const ECBase::ECString* name);
};
// FUNCTION: 0x00747BA0
void CAppearance::SetMorphName(const ECBase::ECString* name)
{
    int pos = name->find(L'.', 0);
    headMorphName = pos <= 0 ? (const std::wstring&)*name : (const std::wstring&)name->Left(pos);
}

