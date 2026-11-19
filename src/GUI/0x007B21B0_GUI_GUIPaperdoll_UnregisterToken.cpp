// Candidate for 0x007B21B0 GUI::GUIPaperdoll::UnregisterToken.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class TokenData {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned int GetTokenHash(const std::wstring& name);
};

class TokenManager {
public:
    int pad0;
    TokenData data;   // +0x4
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

namespace GUI {
class GUIPaperdoll {
public:
    void UnregisterToken();
};
}

// FUNCTION: 0x007B21B0
void GUI::GUIPaperdoll::UnregisterToken()
{
    std::wstring name(L"Paperdoll");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = tm->data.GetTokenHash(name);
    tm->ClearObject(h);
}
