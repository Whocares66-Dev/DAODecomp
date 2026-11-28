// Candidate for 0x005BA350 SoundEventInstance::~SoundEventInstance.

#include "VC8StringOperations.h"
#include "EclipsePrivate/CContent.h" // verified class header (tools/adopt.py)
struct SoundMapResult;
namespace std
{
template <class K, class V> class map
{
  public:
    SoundMapResult find(const K &key);
    void FUN_005B8160(SoundMapResult *iter);
};
template <class T> class vector
{
  public:
    int pad[4];
    ~vector();
};
template <> class vector<void *>
{
  public:
    int pad0;
    void **first;
    void **last;
    int pad1;
    __forceinline bool empty() const
    {
        return !(first && static_cast<unsigned>(last - first) > 0);
    }
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<void *>
{
  public:
    void DeleteAllAndClear(char free);
};
} // namespace ECBase

class Core
{
  public:
    template <class T> void VectorRemoveValue(const T &value);
};

void __cdecl _invalid_parameter_noinfo();

class SoundDuck;
struct EventProperties;
class SoundEventInstance;

struct SoundMapNode
{
    SoundMapNode *left;
    SoundMapNode *next;
    SoundMapNode *right;
    std::wstring eventPath;
    std::vector<void *> *list;
};

struct SoundMapResult
{
    SoundMapNode *volatile head;
    SoundMapNode *volatile node;
    bool found;
};

class SoundManager
{
  public:
    char pad0[0xb8];
    std::map<std::wstring, std::vector<void *> *> instancesByPath;
    __forceinline std::vector<void *> *PlaybackList(const SoundMapResult &r) const
    {
        SoundMapNode *head = r.head;
        if (!head)
            _invalid_parameter_noinfo();
        SoundMapNode *node = r.node;
        if (node == head->next)
            _invalid_parameter_noinfo();
        return node->list;
    }
    static SoundManager *Get();
    void UnregisterInstance(SoundEventInstance *instance);
    unsigned char UnloadProject(const std::wstring &name, unsigned char force);
};

struct SoundMusic
{
    std::wstring track;
    unsigned char returnToMain;
    float delay;
    SoundMusic() : returnToMain(0), delay(0.0f)
    {
    }
};

class SoundEventInstance
{
  public:
    int unk0;
    int unk4;
    float timeSinceStart;
    float timeAudible;
    float maxDistance;
    int maxPlaybacks;
    int is3D;
    int unk1C;
    int timeParamIndex;
    float occlusionDirectWanted;
    float occlusionReverbWanted;
    float occlusionDirectApplied;
    float occlusionReverbApplied;
    float distanceScale;
    std::wstring projectName;
    std::wstring reverbPreset;
    EclipsePrivate::CContent *content;
    EventProperties *cachedProperties;
    ECBase::ECDynArray<SoundDuck *> ducks;
    std::vector<std::wstring> pauseCategories;
    SoundMusic music;
    unsigned char holdsProject;
    unsigned char occludable;
    unsigned char ownedByManager;
    unsigned char useMaxPlaybacksFix;
    unsigned char notWanted;
    unsigned char occlusionSnap;
    char pad1[0x2];
    float listenerDistance;

    SoundEventInstance();
    ~SoundEventInstance();
    void CreateContent();
    bool Stop(unsigned char immediate);
    bool GetEventPath(std::wstring *outName);
};

// FUNCTION: 0x005BA350
SoundEventInstance::~SoundEventInstance()
{
    ducks.DeleteAllAndClear(0);
    Stop(0);
    if (useMaxPlaybacksFix != 0)
    {
        struct
        {
            std::wstring value;
            char padding[0];
        } name;

        GetEventPath(&name.value);
        SoundMapResult r = SoundManager::Get()->instancesByPath.find(name.value);
        if (r.found != 0)
        {
            std::vector<void *> *list = SoundManager::Get()->PlaybackList(r);
            if (list != 0)
            {
                ((Core *)list)->VectorRemoveValue<void *>(this);
                if (list->empty())
                {
                    SoundManager::Get()->instancesByPath.FUN_005B8160(&r);
                    delete list;
                }
            }
        }
    }
    SoundManager::Get()->UnregisterInstance(this);
    if (cachedProperties != 0)
    {
        ::operator delete(cachedProperties);
        cachedProperties = 0;
    }
    if (content != 0)
    {
        delete content;
        content = 0;
    }
    if (holdsProject != 0)
    {
        const std::wstring *project = &projectName;
        SoundManager::Get()->UnloadProject(*project, 0);
    }
}
