namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int strongCount;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace GraphicsStructures {
class Morph;
}

// FUNCTION: 0x0056B110
template <>
Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::SynchSafePointerList()
{
    strongCount = 0;
}
