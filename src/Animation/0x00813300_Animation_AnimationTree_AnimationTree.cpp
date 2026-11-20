#include <hash_map>

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    ~SynchSafePointerListBase();
    virtual void* ScalarDeletingDestructor(unsigned int flags);
    virtual bool IsUnreferenced();
    char pad0[0x14 - 4];
    unsigned int strongCount;
};

template<class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};
}

class Resources {
public:
    Resources();
    ~Resources();
    Resources& operator=(const Resources& other);
    int unk0;
};

namespace Animation {
struct HashMap {
    stdext::hash_map<unsigned int, int> map;
    int unk28;
    int unk2C;
    HashMap() : unk28(0), unk2C(0) {}
};

#pragma vtordisp(off)
class AnimationTree : public Multithreading::SynchSafePointerList<AnimationTree> {
public:
    AnimationTree(void* gff, const Resources& resources);
    virtual void* ScalarDeletingDestructor(unsigned int flags);
    virtual void CreateInstance();
    void Load(void* gff);
private:
    Resources unk8;
    void* unkC;
    int unk10;
    int unk14;
    int* unk18;
    unsigned int unk1C;
    char pad20[4];
    HashMap map24;
};
}

// FUNCTION: 0x00813300
Animation::AnimationTree::AnimationTree(void* gff, const Resources& resources)
{
    unk8 = resources;
    Load(gff);
    unkC = 0;
}
