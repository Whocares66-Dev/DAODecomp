namespace std
{
struct wstring
{
    int pad[7];
    wstring operator+(wchar_t ch) const;
};
} // namespace std

namespace SmartData
{
class Attribute
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual std::wstring Slot12();
};

class TokenManager
{
  public:
    int unk0;
    void *ResolvePath(const std::wstring &path, void *trail);
    std::wstring GetTokenText(const std::wstring &tokenPath);
};

extern Attribute g_nullAttribute;
} // namespace SmartData

// FUNCTION: 0x005C7000
std::wstring SmartData::TokenManager::GetTokenText(const std::wstring &tokenPath)
{
    volatile int tmp = 0;
    SmartData::Attribute *attr = (SmartData::Attribute *)ResolvePath(tokenPath, 0);
    if (attr != 0 && attr != &g_nullAttribute)
    {
        return attr->Slot12();
    }
    return tokenPath + L'?';
}
