namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
private:
    int pad[7];
};
}

class TokenObject {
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
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual int GetNumMembers();
};

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    TokenObject* Find(const std::wstring& name, void* unused);
};
}

struct FSReturnValue {
    int type;
    int unk4;
    double value;
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void GetNumMembers(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x0051BE40
void GuiFSCommand::GetNumMembers(GuiMovie* movie, const char* name)
{
    TokenObject* token;
    {
        std::wstring key(name);
        token = SmartData::TokenManager::Get()->Find(key, 0);
    }
    if (token) {
        int n = token->GetNumMembers();
        FSReturnValue v;
        v.type = 3;
        v.value = (double)n;
        movie->SetFSCommandReturnValue((int)&v);
    }
}
