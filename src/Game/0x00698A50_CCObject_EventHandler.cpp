// Candidate for 0x00698A50 CCObject::EventHandler.

namespace std {
class wstring;
}

// The shared header has a partial CDataArrays declaration. Add the two
// nonvirtual accessors used here at its GetFlag declaration.
#define GetFlag(indexType) GetFlag(indexType); int GetObject(unsigned int); std::wstring* GetString(unsigned int)
#include "SEffectsHolder.h"
#undef GetFlag

class CScriptEvent;
namespace SmartData {
class Attribute {
public:
    int pad[4];
    int Get();
};
}

class CVirtualMachine {
public:
    void RunScriptSituation(void** savedScript, int a, int b);
    void RunScript(std::wstring* name, int a, int b, int c);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CVirtualMachine* g_VirtualMachine;

struct EffectRec {
    char pad[0x20];
    int id;
};

class CCObject {
public:
    virtual ~CCObject();
    virtual void SetId(unsigned int id);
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
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual int vfB4();
    virtual bool OnAnimationEvent(void* event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void* GetObjectById(unsigned int objectId);
    virtual void EventHandler(int event, int a, void* data, int b, int c);
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void RemoveFromArea();

    void RunEventScript(CScriptEvent* ev);

    SmartData::Attribute attr4;      // 0x04
    unsigned char typeId;            // 0x14
    char pad0[0x70 - 0x15];
    char fx[sizeof(SEffectsHolder)];               // 0x70
    char pad1[0x2a8 - (0x70 + sizeof(SEffectsHolder))];
    CScriptEvent* currentScriptEvent; // 0x2a8
    char pad2[0x2bc - 0x2ac];
    unsigned char destroyable;       // 0x2bc
};

// FUNCTION: 0x00698A50
void CCObject::EventHandler(int event, int a, void* data, int b, int c)
{
    if (event == 1) {
        void* d = data;
        if (d != 0) {
            g_pVirtualMachine->RunScriptSituation((void**)d, attr4.Get(), event);
            return;
        }
    }
    else if (event == 0x1c) {
        void* d = data;
        if (d != 0) {
            g_VirtualMachine->RunScriptSituation((void**)d, attr4.Get(), 1);
            return;
        }
    }
    else {
        if (event == 3) {
            Play((int)data, 1.0f, -2.0f, 1);
            return;
        }
        if (event == 4) {
            OnAnimationEvent(data, false);
            return;
        }
        if (event == 10) {
            void* p = data;
            RunEventScript((CScriptEvent*)&p);
            return;
        }
        if (event == 8 || event == 0x13) {
            void* d = data;
            if (d == 0) {
                return;
            }
            int o = ((CDataArrays*)d)->GetObject(0);
            if (o != a) {
                return;
            }
        }
        else if (event == 0x1d) {
            currentScriptEvent = (CScriptEvent*)data;
        }
        else {
            if (event == 0xb) {
                if (destroyable == 0) {
                    return;
                }
                RemoveFromArea();
                delete this;
                return;
            }
            if (event == 5) {
                reinterpret_cast<SEffectsHolder*>(fx)->AddEffect(data);
                return;
            }
            if (event == 0xe) {
                if (data == 0) {
                    return;
                }
                reinterpret_cast<SEffectsHolder*>(fx)->RemoveEffectById(((EffectRec*)data)->id);
                return;
            }
            if (event == 2) {
                RemoveFromArea();
            }
            return;
        }
        int g = attr4.Get();
        g_pVirtualMachine->RunScript(((CDataArrays*)data)->GetString(0), g, 1, -1);
    }
}
