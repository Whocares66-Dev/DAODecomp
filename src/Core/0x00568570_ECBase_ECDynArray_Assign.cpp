namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* ptr;
};
}

namespace GraphicsStructures {
struct ObjectBlueprint {
    int pad0[1];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    void operator=(void* other);
    void* Assign(void* other);
};
}

// FUNCTION: 0x00568570
void* ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign(void* other)
{
    this->operator=(other);
    return this;
}
