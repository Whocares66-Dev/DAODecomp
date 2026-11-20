namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    const wchar_t* c_str() const { return res >= 8 ? ptr : buf; }
private:
    int proxy;
    union { wchar_t buf[8]; wchar_t* ptr; };
    unsigned size;
    unsigned res;
};
}

struct FSCommandValue {
    int type;
    int unk4;
    int value;
    int unkC;
};

static __forceinline FSCommandValue* Fill(FSCommandValue& v, int t, const wchar_t* s) {
    v.type = t;
    v.value = (int)s;
    return &v;
}

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual std::wstring GetStr();
};

class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(const std::wstring& key, void* extra);
};

extern int g_nullAttribute;
}

class GuiFSCommand {
public:
    static void GetValue(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x0051D3B0
void GuiFSCommand::GetValue(GuiMovie* movie, const char* name)
{
    SmartData::Attribute* attr;
    {
        std::wstring key(name);
        attr = SmartData::TokenManager::Get()->Find(key, 0);
    }
    if (attr != 0) {
        if ((void*)attr == (void*)&SmartData::g_nullAttribute) {
            FSCommandValue v;
            v.type = 1;
            v.value = 0;
            movie->SetFSCommandReturnValue((int)&v);
            return;
        }
        FSCommandValue v;
        movie->SetFSCommandReturnValue((int)Fill(v, 5, attr->GetStr().c_str()));
    }
}
