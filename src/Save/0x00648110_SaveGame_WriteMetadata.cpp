namespace std {
class wstring {
public:
    int allocator;
    wchar_t buf[8];
    int size;
    int res;
    wstring() {}
    ~wstring();
    void operator=(const wstring& s);
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    unsigned int b;
    unsigned int c;
    bool HasField(unsigned int id);
    void SetStringById(unsigned int id, void* value);
    void SetStringById(unsigned int id, const std::wstring& value);
    void SetInt32(unsigned int fieldId, const int& value);
};
}

class LocString {
public:
    LocString();
    void* GetText();
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class Stub {
public:
    LocString* GetAddress_0xC();
};

class CreatureAbilities {
public:
    std::wstring GetModuleListWithCurrent();
    std::wstring GetModuleOverrideListWithCurrent();
};

class CCCreatureStats {
public:
    int GetClass();
    int GetBackground();
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
};

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class CAppearance {
public:
    char pad0[0x50];
    unsigned char gender;
};

class CCCreature {
public:
    CCCreatureStats* GetStats();
    int GetLevel();
    int GetRacialType();
    char pad0[0x7b0];
    CAppearance* appearance;
    char pad1[0x10];
    SmartData::Attribute<CCCreatureStats*> stats;
};

class CCParty {
public:
    unsigned int GetHero();
};

class CCModule;

class Journal {
public:
    char pad0[0x1a4];
    LocString storyText;
};

class CCPlayer {
public:
    unsigned int GetControlledCreatureAreaId();
    int ForScript_GetPlayTime();
};

class CCArea {
public:
    char pad0[0x158];
    LocString areaName;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
    CCModule* GetModule();
    Journal* GetJournal();
    CCArea* GetAreaById(unsigned int id);
    char pad0[0xd0];
    CCPlayer* player;
};

class SaveGame {
public:
    void WriteMetadata(void* saveName);
    void CreateMetaFile();
    void GetMetaRootStruct(void* outHandle);
    char pad0[0x10];
};

extern CClientExoApp* g_clientExoApp;
// FUNCTION: 0x00648110
void SaveGame::WriteMetadata(void* saveName)
{
    void* name = saveName;
    Gff4::BlockRef root;
    CreateMetaFile();
    GetMetaRootStruct(&root);
    if (root.a != 0) {
        CClientExoApp* app = g_clientExoApp;
        CCCreature* creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (root.HasField(0x41a7) && creature != 0) {
            Stub* s = (Stub*)((char*)creature + 0xd4);
            LocString* name = s->GetAddress_0xC();
            root.SetStringById(0x41a7, name->GetText());
        }
        if (root.HasField(0x41a8)) {
            root.SetStringById(0x41a8, name);
        }
        CCCreatureStats* stats = creature->GetStats();
        CreatureAbilities* abil = stats->creatureAbilities;
        if (abil != 0 && g_clientExoApp != 0) {
            if (g_clientExoApp->GetModule() != 0) {
                if (root.HasField(0x41a9)) {
                    root.SetStringById(0x41a9, abil->GetModuleListWithCurrent());
                }
                if (root.HasField(0x41aa)) {
                    root.SetStringById(0x41aa, abil->GetModuleOverrideListWithCurrent());
                }
            }
        }
        LocString local;
        unsigned int areaId = g_clientExoApp->player->GetControlledCreatureAreaId();
        CCArea* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            local.resolved = area->areaName.resolved;
            local.stringId = area->areaName.stringId;
            local.text = area->areaName.text;
            local.tlkFlag = area->areaName.tlkFlag;
            local.hasText = area->areaName.hasText;
            local.isLiteral = area->areaName.isLiteral;
        }
        root.SetStringById(0x41a0, local.GetText());
        Journal* journal = g_clientExoApp->GetJournal();
        root.SetStringById(0x407f, journal->storyText.GetText());
        {
            CCPlayer* player = g_clientExoApp->player;
            int playTime = 0;
            if (player != 0) {
                playTime = player->ForScript_GetPlayTime();
            }
            root.SetInt32(0x41a1, playTime);
        }
        if (creature != 0) {
            root.SetInt32(0x41a2, creature->GetLevel());
            CCCreatureStats* s2 = creature->stats.Get();
            if (s2 != 0) {
                root.SetInt32(0x41a3, s2->GetClass());
                root.SetInt32(0x41a6, s2->GetBackground());
            }
            root.SetInt32(0x41a5, creature->GetRacialType());
            CAppearance* ap = creature->appearance;
            if (ap != 0) {
                root.SetInt32(0x41a4, ap->gender);
            }
        }
    }
}
