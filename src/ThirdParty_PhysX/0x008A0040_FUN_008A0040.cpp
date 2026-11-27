#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// Initializes the cloth attachment descriptor before it is loaded or compared.
// FUNCTION: 0x008A0040
NXU::NxClothAttachDesc::NxClothAttachDesc()
    : mAttachActor(0), mAttachShapeIndex(0), mTwoWay(false),
      mTearable(false), mCore(false), mInstance(0)
{
}
