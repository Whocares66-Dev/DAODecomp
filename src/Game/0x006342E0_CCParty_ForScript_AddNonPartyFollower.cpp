namespace std {
template<class T> class vector {
public:
    void push_back(T* value);
};
}

class Core {
public:
    template<class T> bool VectorContains(T* value);
};

class Stub {
public:
    int pad[0x1c / 4];
    void* GetAddress_0xC();
};

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A();
    virtual bool IsActive();
};

class CCCreature {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void IsActive();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf2A(); virtual void vf2B();
    virtual void vf2C(); virtual void vf2D(); virtual void vf2E(); virtual void vf2F();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33();
    virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37();
    virtual void vf38(); virtual void vf39(); virtual void vf3A(); virtual void vf3B();
    virtual void vf3C(); virtual void vf3D(); virtual void vf3E(); virtual void vf3F();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf4A(); virtual void vf4B();
    virtual void vf4C(); virtual void vf4D(); virtual void vf4E(); virtual void vf4F();
    virtual void SetActive(int a);
    virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54();
    virtual void UpdateAILevel();
    int pad0[(0x70 - 4) / 4];
    SEffectsHolder effects;
    int pad1[(0x240 - 0x74) / 4];
    int unk240;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct LodManager {
    char pad0[0x24];
    float bandPassTimer;
};
extern LodManager g_lodManager;

class CCParty {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    int pad0[(0x244 - 4) / 4];
    Stub poolMembers;
    std::vector<unsigned int> nonPartyFollowerIds;
    int ForScript_AddNonPartyFollower(unsigned int id);
};

// FUNCTION: 0x006342E0
int CCParty::ForScript_AddNonPartyFollower(unsigned int id)
{
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature == 0) {
        return 0;
    }
    if (!reinterpret_cast<Core*>(&nonPartyFollowerIds)->VectorContains(&id)) {
        if (!reinterpret_cast<Core*>(poolMembers.GetAddress_0xC())->VectorContains(&id)) {
            nonPartyFollowerIds.push_back(&id);
            creature->UpdateAILevel();
            creature->unk240 = 0;
            if (!creature->effects.IsActive()) {
                creature->SetActive(1);
            }
            g_lodManager.bandPassTimer = -1.0f;
            vf19();
            return 1;
        }
    }
    return 0;
}




