namespace GraphicsStructures {
class Mesh;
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

// FUNCTION: 0x00555670
Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::SynchSafePointerList()
{
    SynchSafePointerListBase::unk14 = 0;
}
