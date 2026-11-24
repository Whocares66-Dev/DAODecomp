#include "ECBase/ECString.h"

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
    virtual ECBase::ECString GetStr();
};

class TokenManager {
public:
    static TokenManager* Get();
    Attribute* Find(const ECBase::ECString& key, void* extra);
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
    SmartData::Attribute* attr = SmartData::TokenManager::Get()->Find(name, 0);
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
