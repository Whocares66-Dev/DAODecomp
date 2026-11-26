// Candidate for 0x005B1F50 GraphicsStructures::ObjectNodeTerrain::GetMemoryFootprint.

#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class IMemoryFootprint {
public:
    virtual void Slot0();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class VisObj {
public:
    char pad0[4];
    IMemoryFootprint imf;
};

class ObjectNodeTerrain {
public:
    char pad0[0x160];
    VisObj* unk160;
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

// FUNCTION: 0x005B1F50
void ObjectNodeTerrain::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* s = size;
    unsigned int* h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x470;
    unsigned int a, b;
    if (unk160 != 0) {
        (*(VisObj* volatile*)&unk160)->imf.GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0xC)->ObjectNode::GetMemoryFootprint(reinterpret_cast<int*>(&a), reinterpret_cast<int*>(&b));
    *s = *s + a;
    *h = *h + b;
}

}
