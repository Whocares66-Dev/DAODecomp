#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include "Multithreading/SynchSafePointer.h"


namespace Multithreading {
}

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    ECBase::ECDynArray<ECBase::ECString> names;
    ECBase::ECDynArray<void*> ptrs;
    int pad1;
    Multithreading::SynchSafePointer<void> sync;
    ModelHierarchyReader(unsigned int arg);
    ~ModelHierarchyReader();
};
}

// FUNCTION: 0x00590C80
GraphicsStructures::ModelHierarchyReader::ModelHierarchyReader(unsigned int arg) : pad1(arg)
{
}
