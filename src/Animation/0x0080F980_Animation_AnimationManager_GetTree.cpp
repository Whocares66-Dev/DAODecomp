// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
// The SDK and intrin.h declare these intrinsics with different pointer types.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "Resources.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Gff4/ImageView.h"
#include <new>

// Use the complete Resources interface for AnimationTree's member and constructor.
namespace Animation { typedef ::Resources TreeResources; }
#define Resources TreeResources
#include "Animation/AnimationTree.h"
#undef Resources

// These headers describe different portions of the list implementation.
#define vector HolderVector
#define Mutex HolderMutex
#define SynchSafePointerListBase HolderListBase
#include "Multithreading/SynchSafePointerListBase.h"
#undef SynchSafePointerListBase
#undef Mutex
#undef vector

#define vector PointerListVector
#define SynchSafePointerListBase PointerListBase
#define SynchSafePointerList PointerList
#include "Multithreading/SynchSafePointerList.h"
#undef SynchSafePointerList
#undef SynchSafePointerListBase
#undef vector

#include "Gff4/StructReader.h"

// FindTree returns the owning, two-word handle by value.
namespace Multithreading {
template<> class SynchSafePointer<int> : public General::SafePointer {
public:
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer() { Release(); }
    void Release();
    void* target;
    int weak;
};
}
class XMLParserBase { public: virtual void vf00(); virtual bool vf04(); };
namespace XMLParser2 { XMLParserBase* __cdecl CreateXMLParser(void*, unsigned int); void __cdecl DestroyXMLParser(XMLParserBase*); }
extern int DAT_00AF046C;
namespace Animation {
class AnimationTreeBuilder { public: char pad[0x5c]; AnimationTreeBuilder(void*); ~AnimationTreeBuilder(); void LinkParents(); bool WriteGff(void**, unsigned int*, unsigned int); };
class AnimationManager { public:
    virtual ~AnimationManager(); virtual void GetMemoryFootprint(int*,int*); virtual void Update(double); virtual double GetTime(bool); virtual double GetFrameDelta(bool); virtual void SetPaused(unsigned char); virtual void SetTimeScale(double);
    virtual Multithreading::SynchSafePointer<int> GetTree(void* name);
    virtual void* GetAnimation(void*,void*); virtual void* FindAnimation(void*,void*);
    virtual Multithreading::SynchSafePointer<int> FindTree(void* name);
    virtual void* CreateTreeFromXml(void*,void*,unsigned int); virtual void ListTreeClips(void*,void*,void*); virtual void* PopEvent(unsigned char); virtual void AddEvent(void*,unsigned char); virtual void TakeEventsFor(int,void*,void*); virtual void ClearEvents(unsigned char); virtual float GetAnimationLength(void*); virtual unsigned char IsAdditive(void*); virtual unsigned char IsOverride(void*); virtual double GetEventTime(void*,int); virtual int FlushCache(); virtual void PurgeReleased(); virtual void RegisterAnimation(void*,void*); virtual void RegisterTree(void*,void*); virtual void* LoadAnimation(void*,void*);
};
}
struct SmallImage { void* data; unsigned int size; };
// FUNCTION: 0x0080F980
Multithreading::SynchSafePointer<int> Animation::AnimationManager::GetTree(void* name) {
    Multithreading::SynchSafePointer<int> tree = FindTree(name);
    if (tree.target) return tree;
    Resources res = Resources::Find(name, DAT_00AF046C);
    if (res.resource) {
        SmallImage image;
        unsigned int size = res.Size();
        image.data = res.Data();
        image.size = size;
        if (image.data && image.size > 0x1c && *(unsigned int*)image.data == 0x20464647 && ((unsigned int*)image.data)[1] == 0x302e3456) {
            Gff4::StructReader sr;
            ((Gff4::ImageView*)&image)->GetRootStructReader(&sr);
            AnimationTree* t = new AnimationTree(&sr, res);
            tree.Assign(t);
        } else {
            XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
            AnimationTreeBuilder builder(parser);
            if (parser->vf04()) {
                builder.LinkParents();
                void* outData = 0;
                unsigned int outSize = 0;
                builder.WriteGff(&outData, &outSize, 0x20204350);
                SmallImage view; view.data = outData; view.size = outSize;
                if (static_cast<unsigned char>(((Gff4::StructReader*)&view)->HasGff4Header())) {
                    int aux[4];
                    ((Gff4::ImageView*)&view)->GetRootStructReader(aux);
                    AnimationTree* t = new AnimationTree(aux, outData);
                    tree.Assign(t);
                }
            }
            XMLParser2::DestroyXMLParser(parser);
        }
    }
    if (tree.target) RegisterTree(&tree, name);
    return tree;
}
