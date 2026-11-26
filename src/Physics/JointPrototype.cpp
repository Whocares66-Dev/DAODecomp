#include "VC8StringOperations.h"
#include "Physics/JointPrototype.h"
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

namespace Graphics {

}

// From src/Physics/0x005AF1F0_Physics_JointPrototype_JointPrototype.cpp
// FUNCTION: 0x005AF1F0
Physics::JointPrototype::~JointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x005AF250 Physics::JointPrototype::`scalar deleting destructor'

// From src/Physics/0x00832C70_Physics_JointPrototype_CopyCommonFieldsTo.cpp
// FUNCTION: 0x00832C70
void Physics::JointPrototype::CopyCommonFieldsTo(void* dest)
{
    char* s = (char*)this;
    char* d = (char*)dest;
    *(__m128*)(d + 0x10) = *(__m128*)(s + 0x10);
    *(__m128*)(d + 0x20) = *(__m128*)(s + 0x20);
    *(__m128*)(d + 0x30) = *(__m128*)(s + 0x30);
    *(__m128*)(d + 0x40) = *(__m128*)(s + 0x40);
    *(__m128*)(d + 0x50) = *(__m128*)(s + 0x50);
    *(__m128*)(d + 0x60) = *(__m128*)(s + 0x60);
    *(float*)(d + 0x70) = *(float*)(s + 0x70);
    *(float*)(d + 0x74) = *(float*)(s + 0x74);
    *(unsigned char*)(d + 0x78) = *(unsigned char*)(s + 0x78);
    ((ECBase::ECString*)(d + 0x7c))->operator=(*(ECBase::ECString*)(s + 0x7c));
}
