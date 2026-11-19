namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
};
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    Multithreading::SynchSafePointer GetBlueprint();
private:
    int unk0;
    int data;
};
}

// FUNCTION: 0x0057F3F0
Multithreading::SynchSafePointer GraphicsStructures::PHYToBlueprintBuilder::GetBlueprint()
{
    volatile int zero = 0;
    return Multithreading::SynchSafePointer((char*)this + 4);
}
