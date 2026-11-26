namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
};
}

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    char pad0[0x24];
    Multithreading::SynchSafePointer GetBlueprint();
};
}

// FUNCTION: 0x0057A510
Multithreading::SynchSafePointer GraphicsStructures::ModelHierarchyReader::GetBlueprint()
{
    volatile int zero = 0;
    return Multithreading::SynchSafePointer((char*)this + 0x24);
}
