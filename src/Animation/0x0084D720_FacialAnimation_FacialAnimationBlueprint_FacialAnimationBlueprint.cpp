// Candidate for 0x0084D720 FacialAnimation::FacialAnimationBlueprint::~FacialAnimationBlueprint.

namespace std {
class wstring;
template<class A, class B> struct pair;
template<class T> class list {
public:
    int unk0;
    int size;
    int unk8;
    void clear();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint();
    virtual int GetBoneIndex(void* name);
};
}

struct SubStandIn {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    void FUN_00519860(int n, void* p);
};

struct BoneMapStandIn {
    int unk0;
    std::list<std::pair<unsigned int, std::wstring> > list;   // +4
    SubStandIn sub;     // +0x10
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    ~BoneMapStandIn();
    void Reset() {
        std::list<std::pair<unsigned int, std::wstring> >* lp = &list;
        lp->clear();
        int n = lp->size;
        struct Pair { void* p; int n; } loc;
        loc.p = lp;
        loc.n = n;
        sub.FUN_00519860(9, &loc);
        unk20 = 1;
        unk24 = 1;
    }
};

namespace FacialAnimation {
class IFacialAnimationBlueprint {
public:
};

class FacialAnimationBlueprint : public Graphics::IMemoryFootprint, public IFacialAnimationBlueprint {
public:
    virtual ~FacialAnimationBlueprint();
    virtual void GetMemoryFootprint();
    virtual int GetBoneIndex(void* name);
    virtual void vf0C();
    void* actor;
    BoneMapStandIn boneIndices;
};
}

// FUNCTION: 0x0084D720
FacialAnimation::FacialAnimationBlueprint::~FacialAnimationBlueprint()
{
    boneIndices.Reset();
}
