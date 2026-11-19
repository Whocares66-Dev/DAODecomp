#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const char* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

#pragma pack(push, 1)
struct Blob65 {
    int w0, w1, w2, w3, w4, w5, w6, w7;
    int w8, w9, w10, w11, w12, w13, w14, w15;
    char c;
};

struct LowerPair {
    unsigned short unk0;
    Blob65 src;
    Blob65 out;
};

class CResRef {
public:
    int pad0[8];
    char unk20;
    char unk21[0x20];
    void* CopyLowered(void* out, void* src);
};

class CCArea {
public:
    char pad0[0x80];
    Blob65 res;
};
#pragma pack(pop)

class ResRef {
public:
    CResRef sub;
    ResRef();
    char* ToCString();
};

class CCObject {
public:
    CCArea* Area();
};

class CClientExoApp {
public:
    void* GetControlledCreature();
};

class CVirtualMachine {
public:
    int StackPushString(std::wstring* s);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETAREANAME(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4E00
int ClientScriptCommand::GETAREANAME(int commandId, int argumentCount)
{
    LowerPair p;
    std::wstring result;
    CCObject* obj = (CCObject*)g_clientExoApp->GetControlledCreature();
    if (obj != 0) {
        CCArea* area = obj->Area();
        if (area != 0) {
            char refBuf[0x41];
            ResRef* ref = (ResRef*)refBuf;
            ref->ResRef::ResRef();
            p.src = area->res;
            ref->sub.CopyLowered(&p.out, &p.src);
            char* text = ref->ToCString();
            result = text;
        }
        if (g_VirtualMachine->StackPushString(&result) == 0)
            return -0x27e;
    }
    return 0;
}
