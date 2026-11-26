// Candidate for 0x0069DBB0 CCPlayer::LoadFromSavegame.

#include "SmartData/ObserverNotification.h"
namespace Gff4 {
class Block;
class BlockRef {
public:
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    BlockRef() : block(0), unk4(0), offset(0) {}
    bool HasField(unsigned int id);
    bool IsFieldUnset(unsigned int id);
    unsigned int GetRawDword(unsigned int id, unsigned int* out);
    float GetFloat(unsigned int id, float* def);
    unsigned char GetUInt8(unsigned int id, unsigned char* def);
};
}

class SaveGame {
public:
    Gff4::BlockRef GetPlayerCharStruct();
    Gff4::BlockRef GetPlayerCharCharStruct();
};

class CCParty {
public:
    unsigned int GetHero();
};

class LocString {
public:
    void* GetText();
    void SetText(const wchar_t* text);
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

template<class T, class Lookup, class Storage, class Notification> class Attribute {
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
    virtual void NotifyObservers();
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
    virtual void SetValue(T value);
    T GetValue();
    T* Get();
    int pad4[3];
};
}
class TlkString;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NameAttr;
class CCCreature {
public:
    char pad0[0xd4];
    NameAttr nameAttribute;
};
class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    CCParty* GetParty();
    CCCreature* GetObjectById(unsigned int id);
    void* GetLoadingData();
    __forceinline CCCreature* GetHeroCreature() { return GetObjectById(GetParty()->GetHero()); }
};

extern CClientExoApp* g_clientExoApp;

struct LoadingData {
    char pad0[0x68];
    unsigned char flag68;
};

class PlayTimeSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float GetPlayTime();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb4];
    PlayTimeSource* playTimeSource;
};

class CCPlayer {
public:
    char pad0[0x64];
    FloatAttr attrFloat64;
    BoolAttr attrBool74;
    int playTime;
    int unk88;
    CCCreature* CreateHero(unsigned int arg, Gff4::BlockRef* record, int arg3);
    void RaiseEntryEvents(void* creature);
    int LoadFromSavegame(int arg);
};

// FUNCTION: 0x0069DBB0
int CCPlayer::LoadFromSavegame(int arg)
{
    register unsigned int heroId = 0xffffffff;
    Gff4::BlockRef rec;
    const unsigned int zero = 0;

    if (((LoadingData*)g_clientExoApp->GetLoadingData())->flag68 != 0) {
        Gff4::BlockRef root = g_clientExoApp->saveGame->GetPlayerCharStruct();
        if (root.block != zero) {
            SaveGame* save = g_clientExoApp->saveGame;
            rec = save->GetPlayerCharCharStruct();
            if (rec.block != zero) {
                unsigned int tmp = heroId;
                heroId = rec.GetRawDword(0x17, &tmp);
            }
            if (root.HasField(0x3fa7)) {
                FloatAttr* fa = &attrFloat64;
                float def = fa->GetValue();
                fa->SetValue(root.GetFloat(0x3fa7, &def));
                BoolAttr* ba = &attrBool74;
                unsigned char def8 = ba->GetValue();
                ba->SetValue(root.GetUInt8(0x3fa8, &def8) != 0);
            }
            if (!root.IsFieldUnset(0x3faa)) {
                unsigned int z = zero;
                unk88 = root.GetRawDword(0x3faa, &z);
            } else {
                unk88 = zero;
            }
            EclipseGame* game = EclipseGame::Get();
            playTime = (int)game->playTimeSource->GetPlayTime();
        }
    }
    CCCreature* hero = CreateHero(heroId, &rec, arg);
    CCCreature* creature = g_clientExoApp->GetHeroCreature();
    if (hero != 0 && creature == hero) {
        NameAttr* obj = &hero->nameAttribute;
        LocString* ls = (LocString*)obj->Get();
        ((LocString*)obj->Get())->SetText((const wchar_t*)ls->GetText());
        obj->NotifyObservers();
        RaiseEntryEvents(creature);
        return true;
    }
    return false;
}



