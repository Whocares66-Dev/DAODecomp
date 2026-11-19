// Candidate for 0x005B9330 SoundEventInstance::Stop.

namespace EclipsePrivate {
class CContent {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual bool StopEvent(unsigned char immediate);
};
}

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int unk14;
    int unk18;
    wstring();
    ~wstring();
};

template<class K, class V>
struct map {
    void* find(void* outResult, void* key);
};
}

class WStringMap {
public:
    void* GetFoundValue(void* findResult);
};

class SoundManager {
public:
    static SoundManager* Get();
    char pad0[0xf4];
    std::map<std::wstring, int> nameMap;
};

struct SoundEntry {
    void* a;
    void* b;
    unsigned char c;
};

class SoundEventInstance {
public:
    char pad0[0x8];
    float timeSinceStart;
    float timeAudible;
    char pad1[0x70 - 0x10];
    EclipsePrivate::CContent* content;
    char pad2[0xbe - 0x74];
    unsigned char ownedByManager;
    char pad3[0xc0 - 0xbf];
    unsigned char notWanted;

    void OnStop();
    bool GetCategoryName(void* outWstring);
    bool Stop(unsigned char immediate);
};

// FUNCTION: 0x005B9330
bool SoundEventInstance::Stop(unsigned char immediate)
{
    if (content != 0) {
        if (ownedByManager != 0) {
            timeSinceStart = 9999.0f;
            timeAudible = 9999.0f;
        }
        OnStop();
        std::wstring category;
        GetCategoryName(&category);
        if (category.unk14 != 0) {
            SoundEntry tmp;
            SoundEntry e;
            SoundEntry* found = (SoundEntry*)SoundManager::Get()->nameMap.find(&tmp, &category);
            void* ka = found->a;
            void* kb = found->b;
            unsigned char kc = found->c;
            e.a = ka;
            e.b = kb;
            e.c = kc;
            if (e.c != 0) {
                void** pp = (void**)((WStringMap*)&SoundManager::Get()->nameMap)->GetFoundValue(&e);
                int* obj = (int*)*pp;
                obj[1] = obj[1] - 1;
            }
        }
        notWanted = 1;
        return content->StopEvent(immediate);
    }
    return false;
}
