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

namespace Graphics {
class MaterialPixelShader;
}

// FUNCTION: 0x004FCED0
template <class T>
Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    this->strongCount = 0;
}

void Instantiate_0x004FCED0()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader> x;
}
