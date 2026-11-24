#include "Multithreading/SynchSafePointer.h"
namespace General {
class SafePointer {
public:
    int pad0;
    void* Assign(void* target);
};
}
namespace Multithreading {
}
namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    int pad0[0x28 / 4];
    General::SafePointer safe28;
    Multithreading::SynchSafePointer<void> TakeModel();
};
}
// FUNCTION: 0x00581180
Multithreading::SynchSafePointer<void> GraphicsStructures::MeshXMLBuilder::TakeModel()
{
    Multithreading::SynchSafePointer<void> result(&safe28);
    safe28.Assign(0);
    return result;
}

