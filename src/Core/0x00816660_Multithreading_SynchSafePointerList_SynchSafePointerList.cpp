namespace Animation {
class ModelAnimation;
}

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

// FUNCTION: 0x00816660
template <>
Multithreading::SynchSafePointerList<Animation::ModelAnimation>::SynchSafePointerList()
{
    unk14 = 0;
}
