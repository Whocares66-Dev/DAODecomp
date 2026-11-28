#ifndef WIN32
#define WIN32
#endif
#include <../../../Tools/NxuStream2/NXU_helper.h>

// Default virtual callback on NXU_userNotify: returns true to execute the scene
// instance.
namespace
{
struct NXU_userNotifyInstantiator : public NXU_userNotify
{
    NXU_userNotifyInstantiator()
    {
    }
};
} // namespace

// From src/ThirdParty_PhysX/0x00821570_FUN_00821570.cpp
// FUNCTION: 0x00821570 NXU_userNotify::NXU_preNotifySceneInstance
void Instantiate_NXU_userNotify()
{
    NXU_userNotifyInstantiator dummy;
    (void)dummy;
}

#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089DC90_NXU_EnumToString.cpp
// FUNCTION: 0x0089DC90 NXU::EnumToString
const char *NXU::EnumToString(NxMaterialFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_MF_ANISOTROPIC";
    case 2:
        return "NX_MF_DUMMY1";
    case 4:
        return "NX_MF_DUMMY2";
    case 8:
        return "NX_MF_DUMMY3";
    case 16:
        return "NX_MF_DISABLE_FRICTION";
    case 32:
        result = "NX_MF_DISABLE_STRONG_FRICTION";
        break;
    }
    return result;
}

// Initializes the cloth attachment descriptor before it is loaded or compared.
// From src/ThirdParty_PhysX/0x008A0040_FUN_008A0040.cpp
// FUNCTION: 0x008A0040
NXU::NxClothAttachDesc::NxClothAttachDesc()
    : mAttachActor(0), mAttachShapeIndex(0), mTwoWay(false), mTearable(false), mCore(false), mInstance(0)
{
}

#include <../../../Tools/NxuStream2/NXU_customcopy.h>

// From src/ThirdParty_PhysX/0x008A2390_FUN_008A2390.cpp
// FUNCTION: 0x008A2390
void NXU::NxFixedJointDesc::copyTo(::NxFixedJointDesc &desc, CustomCopy &cc)
{
    NxJointDesc::copyTo(desc, cc);
}

// From src/ThirdParty_PhysX/0x008AA690_FUN_008AA690.cpp
// FUNCTION: 0x008AA690
NXU::NxFixedJointDesc::~NxFixedJointDesc(void)
{
}

#include <../../../Tools/NxuStream2/NXU_PhysicsExport.h>
namespace NXU
{
class NxuPhysicsCollection;

const char *getGlobalString(const char *);
bool addActor(NxuPhysicsCollection *, NxActor *, const char *, const char *);
} // namespace NXU
// From src/ThirdParty_PhysX/0x008B5A10_NXU_addActor.cpp
// FUNCTION: 0x008B5A10
bool NXU::addActor(NxuPhysicsCollection *collection, NxActor *actor, const char *name, const char *userProperties)
{
    NxuPhysicsExport exporter(collection);
    return exporter.Write(actor, getGlobalString(name), getGlobalString(userProperties));
}

#include <../../../Tools/NxuStream2/NXU_SchemaStream.h>

// From src/ThirdParty_PhysX/0x008B7950_FUN_008B7950.cpp
// FUNCTION: 0x008B7950
void NXU::SchemaStream::write(const char *mem, NxU32 size)
{
    writeMem(mem, size);
}

// From src/ThirdParty_PhysX/0x008B7A50_FUN_008B7A50.cpp
// FUNCTION: 0x008B7A50
void NXU::SchemaStream::read(char *mem, NxU32 size)
{
    readMem(mem, size);
}
