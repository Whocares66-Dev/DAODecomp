// Candidate for 0x005B0CD0 GraphicsStructures::ObjectNodeWeapontrail::GetMemoryFootprint.

#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class ObjectNodeWeapontrail {
public:
    char pad0[0x160];
    Graphics::Batch* field16c;
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

// FUNCTION: 0x005B0CD0
void ObjectNodeWeapontrail::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* s = size;
    unsigned int* h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x1e0;
    int a, b;
    if (field16c != 0) {
        (*(Graphics::Batch* volatile*)&field16c)->GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0xC)->ObjectNode::GetMemoryFootprint(&a, &b);
    *s = *s + a;
    *h = *h + b;
}

}
