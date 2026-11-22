#include "Graphics/IMemoryFootprint.h"

class SoundEventInstance;

namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace OC3Ent {
namespace Face {
class FxActorInstance;
void* __cdecl FxAlloc(unsigned int size);
void __cdecl FxFree(void* ptr, unsigned int size);
}
}


namespace OC3Ent { namespace Face {
template<class T> __forceinline void Swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct FxString {
    char* data;
    unsigned capacity, size;
    __forceinline FxString(unsigned n)
        : data(n ? static_cast<char*>(FxAlloc(n)) : 0), capacity(n), size(0) {}
    __forceinline ~FxString() { FxFree(data, capacity); }
    __forceinline const char* GetData() {
        if (!data) {
            FxString temp(16);
            Swap(data, temp.data);
            Swap(capacity, temp.capacity);
            Swap(size, temp.size);
        }
        unsigned length = size;
        data[length] = 0;
        return data;
    }
};
struct FxFaceGraphNodeUserProperty {
    char pad0[0x14];
    FxString* values;
    __forceinline const char* Text() const { return values[0].GetData(); }
    unsigned capacity, size;
};
}}
namespace OC3Ent { namespace Face {
class FxActor {
public:
    struct Node {
        int type;
        char pad4[0x38];
        FxFaceGraphNodeUserProperty* properties;
        char pad40[8];
    };

    char pad0[0x3c];
    Node* elems;
    __forceinline Node& GetNode(unsigned index) const { return elems[index]; }
    char pad40[0x4];
    unsigned int count;
};

}}

namespace FacialAnimation {
using OC3Ent::Face::FxActor;
using OC3Ent::Face::FxActorInstance;
class IFaceAnimatable;
FxActorInstance* CreateFxActorInstance(FxActor* actor);

class FacialAnimationBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~FacialAnimationBlueprint();
    virtual void GetMemoryFootprint(int*, int*);
    virtual int GetBoneIndex(void*);
    virtual unsigned int vf0C();
    OC3Ent::Face::FxActor* actor;
    __forceinline FxActor* GetActor() const { return actor; }
};

class FacialAnimationPlayer : public Graphics::IMemoryFootprint {
public:
    class PoseVector {
    public:
        void Resize(unsigned int count);
        char pad0[0x10];
    };

    static FacialAnimationPlayer* Create(FacialAnimationBlueprint* blueprint);
    FacialAnimationPlayer();
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int*, int*);
    virtual bool SetAnimatable(void* animatable, bool bind);
    virtual bool BindBone(void* name, void* node, int level);
    virtual bool SetPoseStore(void* store);
    virtual bool UnbindBones();
    OC3Ent::Face::FxActorInstance* actorInstance;
    FacialAnimationBlueprint* blueprint;
    IFaceAnimatable* animatable;
    SoundEventInstance* soundInstance;
    PoseVector poses;
    void* poseStore;
    char padV28[0x40];
    double fadeOutStartTime;
    double currentTime;
    char pad78[0x4];
    bool looping;
    bool fadingOut;
    char pad7E[0x2];
    int field80;
    std::wstring animationGroupName;
    std::wstring animationName;
    std::wstring unkBC;
    std::wstring poseStoreKey;
};

}

// FUNCTION: 0x008512E0
FacialAnimation::FacialAnimationPlayer* FacialAnimation::FacialAnimationPlayer::Create(FacialAnimationBlueprint* blueprint)
{
    FacialAnimationPlayer* player = new FacialAnimationPlayer;
    if (!player) return 0;

    player->blueprint = blueprint;
    player->actorInstance = CreateFxActorInstance(blueprint->GetActor());
    if (!player->actorInstance) {
        delete player;
        return 0;
    }

    player->poses.Resize(blueprint->vf0C());
    player->UnbindBones();

    FxActor* actor = blueprint->GetActor();
    for (unsigned i = 0; i < actor->count; ++i) {
        if (actor->GetNode(i).type == 8) {
            {
                std::wstring text(actor->GetNode(i).properties[0].Text());
                player->unkBC = text;
            }
            {
                std::wstring text(actor->GetNode(i).properties[1].Text());
                player->poseStoreKey = text;
            }
            break;
        }
    }
    return player;
}
