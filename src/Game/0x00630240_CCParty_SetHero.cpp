namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CCCreatureStats { public: int ForScript_GetBackgroundDefaultsIndex(); };

namespace SmartData {
template<class T>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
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
    virtual void SetValue(T value);
    T Get();
    char pad[0xc];
};
}

class LocString {
public:
    unsigned int id;
    int pad0;
    std::wstring text;
    int pad1;
    LocString(unsigned int stringId);
    std::wstring* GetText();
};

class Stub {
public:
    LocString* GetAddress_0xC();
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute<unsigned int> attr4;
    int pad1[(0x7c4 - 0x14) / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
};

class ScriptBackend {
public:
    static int __fastcall ForScript_GetBackgroundDefaultsIndex(CCCreatureStats* stats);
};

class GdaTable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool Lookup(unsigned int index, unsigned int key, unsigned int* out);
};

class GdaStore {
public:
    GdaTable* FindTableByName(const std::wstring& name);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CCParty {
public:
    int pad0[0x1F8 / 4];
    SmartData::Attribute<unsigned int> hero;
    int pad1[(0x454 - 0x208) / 4];
    std::wstring firstName;
    std::wstring lastName;
    void SetHero(CCCreature* creature);
};

// FUNCTION: 0x00630240
void CCParty::SetHero(CCCreature* creature)
{
    bool found = false;
    if (creature != 0) {
        LocString* loc = ((Stub*)((char*)creature + 0xd4))->GetAddress_0xC();
        firstName = *loc->GetText();
        unsigned int token = creature->attr4.Get();
        hero.SetValue(token);
        unsigned int bgIndex = 0;
        CCCreatureStats* stats = creature->stats.Get();
        if (stats != 0) {
            bgIndex = stats->ForScript_GetBackgroundDefaultsIndex();
        }
        unsigned int stringId = 0;
        {
            std::wstring name("background_defaults");
            GdaStore* store = g_rules->gdaStore;
            GdaTable* table = store->FindTableByName(name);
            found = table->Lookup(bgIndex, 0x1873d3e9, &stringId);
        }
        if (found) {
            LocString ls(stringId);
            lastName = *ls.GetText();
        }
    }
}


