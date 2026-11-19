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
class MaterialVertexShader;
}

// FUNCTION: 0x004FD2C0
template <>
Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::SynchSafePointerList()
{
    strongCount = 0;
}
