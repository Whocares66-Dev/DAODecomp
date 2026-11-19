namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
};
}

namespace Graphics {
class MaterialTemp {
public:
    char pad0[0x34];
    int unk34;
    void* GetMaterial(void* out);
};
}

// FUNCTION: 0x0050D070
void* Graphics::MaterialTemp::GetMaterial(void* out)
{
    volatile int tmp = 0;
    Multithreading::SynchSafePointer* p = (Multithreading::SynchSafePointer*)out;
    p->Multithreading::SynchSafePointer::SynchSafePointer(&unk34);
    return out;
}
