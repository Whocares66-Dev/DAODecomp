namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
};
}

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    void* GetBlueprint(void* outBlueprintPtr);
};
}

// FUNCTION: 0x005AED00
void* GraphicsStructures::PHYToXMLBuilder::GetBlueprint(void* outBlueprintPtr)
{
    volatile int zero = 0;
    ((Multithreading::SynchSafePointer*)outBlueprintPtr)->Multithreading::SynchSafePointer::SynchSafePointer(0);
    return outBlueprintPtr;
}
