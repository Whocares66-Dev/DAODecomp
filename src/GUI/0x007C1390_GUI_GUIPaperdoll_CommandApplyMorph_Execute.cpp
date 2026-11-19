#include <windows.h>

namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring(const wstring& source);
    ~wstring();
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

class ResourceHandle {
public:
    void operator=(void* source);
};

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    void Release();
    int unk4;
    int unk8;
    ~SynchSafePointer() { Release(); }
};
}

class CCObject {
public:
    void* GetModelObject();
};

class CCCreature {
public:
    void ForScript_SetSoundSet(const std::wstring& name, bool flag);
};

class CCThing {
public:
    char pad0[0x1a8];
    unsigned char flag1A8;
};

class PaperdollSubObject {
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual CCThing* Slot24();
};

class ModelIface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7(void* p);
};

namespace SmartData {
class Attribute {
public:
    char* Get();
    int unk0;
};
}

class GUIPaperdoll {
public:
    class Command {
    public:
        virtual ~Command();
        virtual void Execute() = 0;
        virtual void Finish();
        int unk4;
        int sequence;
        GUIPaperdoll* paperdoll;
    };

    class CommandApplyMorph : public Command {
    public:
        virtual void Execute();
    };

    void SetModelParts3And4Flag(bool flag);
    void RefreshPaperCreature(void* appearance);
    void UpdateCharGenScreenshot();

    static General::SafePointer s_pendingHeadMorph;

    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char pad1[0x120 - 0x60];
    int unk120;
    char pad2[0x130 - 0x124];
    int unk130;
    char pad3[0x140 - 0x134];
    int field140;
    SmartData::Attribute attr144;
    char pad4[0x2f4 - 0x148];
    int field2F4;
};

// FUNCTION: 0x007C1390
void GUIPaperdoll::CommandApplyMorph::Execute()
{
    std::wstring name(*(std::wstring*)(this->paperdoll->attr5c.Get() + 0x96c));
    {
        char* a = this->paperdoll->attr5c.Get();
        char* ap = *(char**)(a + 0x7b0);
        ((ResourceHandle*)(ap + 0x1e4))->operator=(&GUIPaperdoll::s_pendingHeadMorph);
    }
    GUIPaperdoll* pd = this->paperdoll;
    {
        char* a = pd->attr5c.Get();
        pd->RefreshPaperCreature(*(char**)(a + 0x7b0));
    }
    {
        Multithreading::SynchSafePointer<int> tmp(0);
        char* a = this->paperdoll->attr5c.Get();
        char* ap = *(char**)(a + 0x7b0);
        ((ResourceHandle*)(ap + 0x1e4))->operator=(&tmp);
    }
    ((CCCreature*)this->paperdoll->attr5c.Get())->ForScript_SetSoundSet(name, false);
    {
        char* a = this->paperdoll->attr5c.Get();
        PaperdollSubObject* s = (PaperdollSubObject*)(a + 0x70);
        CCThing* t = s->Slot24();
        t->flag1A8 = 1;
    }
    GUIPaperdoll::s_pendingHeadMorph.Assign(0);
    GUIPaperdoll* pd2 = this->paperdoll;
    if ((int)pd2->attr144.Get() == 1) {
        pd2->SetModelParts3And4Flag(false);
    }
    if (this->paperdoll->field140 == 1) {
        void* obj = ((CCObject*)this->paperdoll->attr5c.Get())->GetModelObject();
        char* base = obj ? (char*)obj - 8 : 0;
        ModelIface* ip = (ModelIface*)(base + 8);
        ip->Slot5(&this->paperdoll->unk130);
        ip->Slot7(&this->paperdoll->unk120);
    }
    if (this->paperdoll->field2F4 == this->sequence) {
        this->paperdoll->UpdateCharGenScreenshot();
    }
}
