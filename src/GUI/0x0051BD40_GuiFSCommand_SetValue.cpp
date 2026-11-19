namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    unsigned find(wchar_t c, unsigned off) const;
    wstring substr(unsigned off, unsigned count) const;
private:
    wchar_t* ptr;
    unsigned size;
    unsigned capacity;
    wchar_t buf[8];
};
}

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void SetValue28(const std::wstring* value);
};
extern Attribute g_nullAttribute;

class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(const std::wstring& name, int flags);
};
}

class GuiFSCommand {
public:
    static void SetValue(int unused, const char* text);
};

// FUNCTION: 0x0051BD40
void GuiFSCommand::SetValue(int unused, const char* text)
{
    std::wstring s(text);
    unsigned pos = s.find(0x20, 0);
    std::wstring name = s.substr(0, pos);
    std::wstring value = s.substr(pos + 1, -1);
    SmartData::Attribute* attr = SmartData::TokenManager::Get()->Find(name, 0);
    if (attr != 0 && attr != &SmartData::g_nullAttribute)
        attr->SetValue28(&value);
}
