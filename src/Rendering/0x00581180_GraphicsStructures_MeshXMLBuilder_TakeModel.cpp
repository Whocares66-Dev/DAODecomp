#include "Multithreading/SynchSafePointer.h"
namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    int pad0[0x28 / 4];
    Multithreading::SynchSafePointer<void> safe28;
    Multithreading::SynchSafePointer<void> TakeModel();
};
}
// FUNCTION: 0x00581180
Multithreading::SynchSafePointer<void> GraphicsStructures::MeshXMLBuilder::TakeModel()
{
    Multithreading::SynchSafePointer<void> result(safe28);
    safe28 = (void*)0;
    return result;
}

