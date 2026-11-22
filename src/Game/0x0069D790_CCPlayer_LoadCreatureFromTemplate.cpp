// Candidate for 0x0069D790 CCPlayer::LoadCreatureFromTemplate.

#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
using ECBase::ECString;

// The null-terminated narrow constructor and copy assignment are out of line.
class CreatureNameTemporary {
    __declspec(align(4)) char storage[sizeof(ECString)];
    void FUN_004C0D90();
    void FUN_004C4140(const char*);
public:
    __forceinline CreatureNameTemporary() { FUN_004C0D90(); }
    explicit CreatureNameTemporary(const char* text) { FUN_004C4140(text); }
    ECString& value() { return *reinterpret_cast<ECString*>(storage); }
    ~CreatureNameTemporary() { value().~ECString(); }
};

class CreatureName : public ECString {
public:
    ECString& FUN_004C2AB0(const ECString&);
};
class CResGFF {
public:
    virtual void Slot0(int flags);
    int GetRootStruct(unsigned int* structHandle);
};

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class Lookup, class Storage, class Notify>
class Attribute {
public:
    T Get();
    T value;
};
}

class CExoGFF : public CResGFF {
public:
    CExoGFF(void* name, unsigned int resType);
    char pad0[0x58];
    int field5c;
    char pad1[0xd8 - 0x60];
};

class CCCreature {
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
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    char pad1[0x1cc - 0x8];
    CreatureName name1cc;
    int Load(CExoGFF* reader, unsigned int* root, void* gff, int flag);
};

class CCPlayer {
public:
    static unsigned int __stdcall LoadCreatureFromTemplate(void* templateName, CCCreature* cr, void* gffStruct, int flag);
};


// FUNCTION: 0x0069D790
unsigned int __stdcall CCPlayer::LoadCreatureFromTemplate(void* templateName, CCCreature* cr, void* gffStruct, int flag)
{

    CExoGFF* reader = 0;
    unsigned int root;
    if (cr == 0) {
        return 0xf917;
    }
    {
        reader = new CExoGFF(templateName, 0x7eb);
        if (reader != 0) {
            if (reader->field5c != 0) {

                reader->GetRootStruct(&root);
                int loaded = cr->Load(reader, &root, gffStruct, flag);
                if (!loaded) { reader->Slot0(1); return 0xf917; }
                {
                    reader->Slot0(1);
                    ResRef* name = (ResRef*)templateName;
                    char* text = name->ToCString();
                    CreatureNameTemporary tmp(text);
                    cr->name1cc.FUN_004C2AB0(tmp.value());
                    cr->Slot86();
                    CreatureNameTemporary result;
                    void* data = tmp.value().layout().data4;
                    if (tmp.value().layout().capacity18 < 8) {
                        data = &tmp.value().layout().data4;
                    }
                    ECBase::ECString::Format(&result.value(), (unsigned short*)L"(%u)%ls", cr->attr4.Get(), data);
                    return 0;
                }
            }
            reader->Slot0(1);
        }
    }
    return 0xf917;
}







