#include "GraphicsStructures/PHYBuilder.h"  // verified class header (tools/adopt.py)
namespace General {
class SafePointer {
public:
    void Assign(void* target);
    int ptr;
};
}

namespace Stub {
class Dummy {
public:
    void* GetDword_0x0();
};
}

namespace ECBase {
class ECString {
public:
    bool FUN_004C0E80(void* s);
    void Assign(void* s);
};
}

namespace GraphicsStructures {
class ObjectBlueprint {
public:
    ObjectBlueprint(int unused);
    int pad[0x58];
};



class PHYToBlueprintBuilder : public PHYBuilder {
public:
    void BeginRoot(void* wideName);
private:
    General::SafePointer data;
};
}

// FUNCTION: 0x005B04A0
void GraphicsStructures::PHYToBlueprintBuilder::BeginRoot(void* wideName)
{
    if (data.ptr != 0) {
        if (((ECBase::ECString*)((char*)((Stub::Dummy*)&data)->GetDword_0x0() + 8))->FUN_004C0E80(wideName))
            data.Assign(0);
        if (data.ptr != 0)
            return;
    }
    GraphicsStructures::ObjectBlueprint* bp = new GraphicsStructures::ObjectBlueprint(1);
    data.Assign(bp);
    ((ECBase::ECString*)((char*)((Stub::Dummy*)&data)->GetDword_0x0() + 8))->Assign(wideName);
}
