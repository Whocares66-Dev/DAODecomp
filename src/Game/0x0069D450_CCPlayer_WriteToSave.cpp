// Candidate for 0x0069D450 CCPlayer::WriteToSave.

namespace Gff4 {
class BlockRef {
public:
    unsigned int unk0;
    int unk4;
    int unk8;
    bool HasField(unsigned int id);
    void SetFloat(unsigned int fieldId, float* value);
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
};
}

class SaveGame {
public:
    void GetPlayerCharStruct(void* outHandle);
    void GetPlayerCharCharStruct(void* outHandle);
};

class CCParty {
public:
    unsigned int GetHero();
};

class CCreatureVirt {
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
    virtual void Slot21(void* s);
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    float GetFloat_0xC();
    unsigned char GetByte_0xC();
};

class ScriptBackend {
public:
    int ForScript_GetPlayTime();
};

class CCPlayer {
public:
    char pad0[0x64];
    int unk64[4];
    unsigned char unk74;
    void WriteToSave();
};

// FUNCTION: 0x0069D450
void CCPlayer::WriteToSave()
{
    union { float f; int i; } tmp;
    Gff4::BlockRef local_18;
    Gff4::BlockRef local_c;
    g_clientExoApp->saveGame->GetPlayerCharStruct(&local_18);
    if (local_18.unk0 != 0) {
        g_clientExoApp->saveGame->GetPlayerCharCharStruct(&local_c);
        if (local_c.unk0 != 0) {
            CClientExoApp* app = g_clientExoApp;
            CCParty* party = g_clientExoApp->GetParty();
            unsigned int id = party->GetHero();
            CCreatureVirt* c = (CCreatureVirt*)app->GetCreatureById(id);
            if (c != 0) {
                c->Slot21(&local_c);
            }
            if (local_18.HasField(0x3fa7)) {
                tmp.f = reinterpret_cast<Stub*>(&unk64[0])->GetFloat_0xC();
                local_18.SetFloat(0x3fa7, &tmp.f);
                unsigned char b = reinterpret_cast<Stub*>(&unk74)->GetByte_0xC();
                local_18.SetUInt8(0x3fa8, &b);
            }
            tmp.i = reinterpret_cast<ScriptBackend*>(this)->ForScript_GetPlayTime();
            local_18.SetInt32(0x3faa, &tmp.i);
        }
    }
}
