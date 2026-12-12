#include "PCH/AnimationPCH.h"
#include <limits>
#include "AnimBaseHead.h"
#include "Math/Matrix4x4f.h"
#include "Math/Matrix4x4fArray.h"

static float DAT_00c4c59c = std::numeric_limits<float>::infinity();

// FUNCTION: 0x00AD4DD0 `dynamic initializer for 'DAT_00c4c59c''

// FUNCTION: 0x00A69960
AnimBaseHead::AnimBaseHead()
{
    flags |= 4;
}

// FUNCTION: 0x00A69980
AnimBaseHead::~AnimBaseHead()
{
    AnimBaseWield::Unload();
}

// FUNCTION: 0x00A699E0 AnimBaseHead::`scalar deleting destructor'
