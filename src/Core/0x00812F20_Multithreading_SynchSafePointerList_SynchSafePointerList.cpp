namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int strongCount;
    unsigned int unk14;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace Animation {
class AnimationTree;
}

// FUNCTION: 0x00812F20
template <>
Multithreading::SynchSafePointerList<Animation::AnimationTree>::SynchSafePointerList()
{
    unk14 = 0;
}
