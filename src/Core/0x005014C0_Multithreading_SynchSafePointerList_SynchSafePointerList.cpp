namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int list[4];
    unsigned int strongCount;
    int mutexPad[4];
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace Graphics {
class MaterialObject;
}

// FUNCTION: 0x005014C0
template <class T>
Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    strongCount = 0;
}

template Multithreading::SynchSafePointerList<Graphics::MaterialObject>::SynchSafePointerList();
