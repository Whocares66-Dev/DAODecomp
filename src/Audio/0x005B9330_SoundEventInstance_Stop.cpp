// Candidate for 0x005B9330 SoundEventInstance::Stop.

#include "VC8StringOperations.h"
#include "EclipsePrivate/CContent.h" // verified class header (tools/adopt.py)
class WStringMap
{
  public:
    void *Find(void *outResult, void *key); // 0x00A5E9F0
    void *GetFoundValue(void *findResult);
};

class SoundManager
{
  public:
    static SoundManager *Get();
    char pad0[0xf4];
    WStringMap nameMap;
};

struct SoundEntry
{
    void *a;
    void *b;
    unsigned char c;
};

class SoundEventInstance
{
  public:
    char pad0[0x8];
    float timeSinceStart;
    float timeAudible;
    char pad1[0x70 - 0x10];
    EclipsePrivate::CContent *content;
    char pad2[0xbe - 0x74];
    unsigned char ownedByManager;
    char pad3[0xc0 - 0xbf];
    unsigned char notWanted;

    void OnStop();
    bool GetCategoryName(void *outWstring);
    bool Stop(bool immediate);
};

// FUNCTION: 0x005B9330
bool SoundEventInstance::Stop(bool immediate)
{
    if (content != 0)
    {
        if (ownedByManager != 0)
        {
            timeSinceStart = 9999.0f;
            timeAudible = 9999.0f;
        }
        OnStop();
        struct
        {
            SoundEntry tmp;
            std::wstring category;
        } locals;
        GetCategoryName(&locals.category);
        if (locals.category.size() != 0)
        {
            SoundEntry e;
            SoundEntry *found = (SoundEntry *)SoundManager::Get()->nameMap.Find(&locals.tmp, &locals.category);
            void *ka = found->a;
            void *kb = found->b;
            unsigned char kc = found->c;
            e.a = ka;
            e.b = kb;
            e.c = kc;
            if (e.c != 0)
            {
                void **pp = (void **)((WStringMap *)&SoundManager::Get()->nameMap)->GetFoundValue(&e);
                int *obj = (int *)*pp;
                obj[1] = obj[1] - 1;
            }
        }
        notWanted = 1;
        return content->Stop(immediate);
    }
    return false;
}
