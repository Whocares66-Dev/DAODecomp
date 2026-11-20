// Candidate for 0x0054A2E0 GraphicsStructures::Object::ApplyMorphByName.

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* ptr;
    unsigned int unk;
    ~SynchSafePointer() { Release(); }
    void Release();
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int GetCurrentDriver();
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual Multithreading::SynchSafePointer<void> vf90(const void* name, int value);
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual bool SetMorph(Multithreading::SynchSafePointer<void>* ref, int arg);
    virtual bool ApplyMorphByName(const void* morphName, int morphArg);
};
}

__forceinline GraphicsStructures::GraphicsStructuresManager* manager(GraphicsStructures::GraphicsStructuresManager* m) { return m; }

// FUNCTION: 0x0054A2E0
bool GraphicsStructures::Object::ApplyMorphByName(const void* morphName, int morphArg)
{
    GraphicsStructures::GraphicsStructuresManager* mgr;
    D3DDriver::D3DGraphicsDriverManager* d3d = D3DDriver::D3DGraphicsDriverManager::Get();
    mgr = GraphicsStructures::GraphicsStructuresManager::Get();
    Multithreading::SynchSafePointer<void> ref = manager(mgr)->vf90(morphName, d3d->GetCurrentDriver());
    if (ref.ptr == 0) {
        return false;
    }
    return this->SetMorph(&ref, morphArg);
}
