#include "ECBase/ECString.h"
#include <windows.h>


namespace SmartData {
class Token {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual int vf13();
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(ECBase::ECString* name, unsigned int zero);
};
}

namespace Messages {
void* FromGFxValues(void* name, void* args, unsigned int count);
}

struct SendArgs {
    int pad0[2];
    const char* name;
};

class GuiExternal {
public:
    static void* BuildSendMessage(void* out, void* args, unsigned int count);
};

// FUNCTION: 0x00524E30
void* GuiExternal::BuildSendMessage(void* out, void* args, unsigned int count) {
    volatile int tmp = 0;
    int* o = (int*)out;
    if (args != 0 && count > 0) {
        const char* name = ((SendArgs*)args)->name;
        ECBase::ECString whole(name);
        unsigned int dot = whole.FUN_004C10F0(L".", 0xffffffff);
        ECBase::ECString head = whole.CheckedSubstring(0, dot);
        ECBase::ECString tail = whole.CheckedSubstring(dot + 1, 0xffffffff);
        SmartData::Token* t = SmartData::TokenManager::Get()->Find(&head, 0);
        if (t) {
            int r = t->vf13();
            if (r) {
                void* p = Messages::FromGFxValues(&tail, (char*)args + 0x10, count - 1);
                if (p) {
                    o[0] = r;
                    o[1] = (int)p;
                    return out;
                }
            }
        }
    }
    o[0] = 0;
    o[1] = 0;
    return out;
}
