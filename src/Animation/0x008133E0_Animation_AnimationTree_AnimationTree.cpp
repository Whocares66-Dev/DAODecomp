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

struct Stub {
    int unk0;
    Stub();
    ~Stub();
    void* ClearDword_0x0();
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
    AnimationTree(void* gff, void* buffer);
    virtual void* ScalarDeletingDestructor(unsigned int flags);
    virtual void CreateInstance();
    void Load(void* gff);
private:
    Stub unk8;
    void* unkC;
    int unk10;
    int unk14;
    int* unk18;
    unsigned int unk1C;
    char pad20[4];
    HashMap map24;
};
}

// FUNCTION: 0x008133E0
Animation::AnimationTree::AnimationTree(void* gff, void* buffer)
{
    unkC = buffer;
    Load(gff);
}
