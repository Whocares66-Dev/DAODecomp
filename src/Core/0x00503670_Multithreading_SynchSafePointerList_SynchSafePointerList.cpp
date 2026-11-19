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

namespace Graphics {
class Material;
}

// FUNCTION: 0x00503670
template <class T>
Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    this->unk14 = 0;
}

template class Multithreading::SynchSafePointerList<Graphics::Material>;
