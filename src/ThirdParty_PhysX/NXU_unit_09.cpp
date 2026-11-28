#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089DDF0_NXU_EnumToString.cpp
// FUNCTION: 0x0089DDF0 NXU::EnumToString
const char *NXU::EnumToString(NxActorFlag value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_AF_DISABLE_COLLISION";
    case 2:
        return "NX_AF_DISABLE_RESPONSE";
    case 4:
        return "NX_AF_LOCK_COM";
    case 8:
        return "NX_AF_FLUID_DISABLE_COLLISION";
    case 16:
        return "NX_AF_CONTACT_MODIFICATION";
    case 32:
        return "NX_AF_FORCE_CONE_FRICTION";
    case 64:
        result = "NX_AF_USER_ACTOR_PAIR_FILTERING";
        break;
    }
    return result;
}

#include <../../../Tools/NxuStream2/NXU_SchemaStream.h>

namespace NXU
{
// From src/ThirdParty_PhysX/0x008B7CA0_FUN_008B7CA0.cpp
// FUNCTION: 0x008B7CA0
void SchemaStream::read(NxVec3 *param, unsigned int count)
{
    if (mFlipEndian != 0)
    {
        for (; count > 0; count = count - 1)
        {
            read(*param);
            ++param;
        }
        return;
    }
    readMem(param, count * 12);
}
} // namespace NXU

#include <../../../Tools/NxuStream2/NXU_customcopy.h>
#include <../../../Tools/NxuStream2/NXU_helper.h>
#include <string.h>

// From src/ThirdParty_PhysX/0x008BC5C0_NXU_CustomCopy_getConvexMeshFromName.cpp
// FUNCTION: 0x008BC5C0
NxConvexMesh *NXU::CustomCopy::getConvexMeshFromName(const char *name)
{
    NxConvexMesh *result = 0;
    NxuPhysicsCollection *c = mCurrentCollection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->mConvexMeshes.size()))
        {
            NxConvexMeshDesc **p = c->mConvexMeshes.begin();
            do
            {
                NxConvexMeshDesc *entry = *p;
                if (strcmp(entry->mId, name) == 0)
                {
                    NxConvexMesh *mesh = static_cast<NxConvexMesh *>(entry->mInstance);
                    if (!mesh)
                        reportWarning("ConvexMesh %s was not successfully created.", name);
                    result = mesh;
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->mConvexMeshes.size()));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BC830_NXU_CustomCopy_getHeightFieldFromName.cpp
// FUNCTION: 0x008BC830
NxHeightField *NXU::CustomCopy::getHeightFieldFromName(const char *name)
{
    NxHeightField *result = 0;
    NxuPhysicsCollection *c = mCurrentCollection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->mHeightFields.size()))
        {
            NxHeightFieldDesc **p = c->mHeightFields.begin();
            do
            {
                NxHeightFieldDesc *entry = *p;
                if (strcmp(entry->mId, name) == 0)
                {
                    result = static_cast<NxHeightField *>(entry->mInstance);
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->mHeightFields.size()));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BCA50_NXU_CustomCopy_getClothMeshFromName.cpp
// FUNCTION: 0x008BCA50
NxClothMesh *NXU::CustomCopy::getClothMeshFromName(const char *name)
{
    NxClothMesh *result = 0;
    NxuPhysicsCollection *c = mCurrentCollection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->mClothMeshes.size()))
        {
            NxClothMeshDesc **p = c->mClothMeshes.begin();
            do
            {
                NxClothMeshDesc *entry = *p;
                if (strcmp(entry->mId, name) == 0)
                {
                    result = static_cast<NxClothMesh *>(entry->mInstance);
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->mClothMeshes.size()));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BCAE0_NXU_CustomCopy_getCompartmentFromName.cpp
// FUNCTION: 0x008BCAE0
NxCompartment *NXU::CustomCopy::getCompartmentFromName(const char *name)
{
    NxCompartment *result = 0;
    NxSceneDesc *c = mCurrentScene;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->mCompartments.size()))
        {
            NxCompartmentDesc **p = c->mCompartments.begin();
            do
            {
                NxCompartmentDesc *entry = *p;
                if (strcmp(entry->mId, name) == 0)
                {
                    result = static_cast<NxCompartment *>(entry->mInstance);
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->mCompartments.size()));
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008BCE60_NXU_CustomCopy_getSoftBodyMeshFromName.cpp
// FUNCTION: 0x008BCE60
NxSoftBodyMesh *NXU::CustomCopy::getSoftBodyMeshFromName(const char *name)
{
    NxSoftBodyMesh *result = 0;
    NxuPhysicsCollection *c = mCurrentCollection;
    if (c && name)
    {
        unsigned int i = 0;
        if (i < (unsigned int)(c->mSoftBodyMeshes.size()))
        {
            NxSoftBodyMeshDesc **p = c->mSoftBodyMeshes.begin();
            do
            {
                NxSoftBodyMeshDesc *entry = *p;
                if (strcmp(entry->mId, name) == 0)
                {
                    result = static_cast<NxSoftBodyMesh *>(entry->mInstance);
                    break;
                }
                ++i;
                ++p;
            } while (i < (unsigned int)(c->mSoftBodyMeshes.size()));
        }
    }
    return result;
}

#include <../../../Tools/NxuStream2/NXU_tinyxml.h>

// From src/ThirdParty_PhysX/0x008D60F0_FUN_008D60F0.cpp
// FUNCTION: 0x008D60F0
void NXU::TiXmlText::CopyTo(TiXmlText *target) const
{
    TiXmlNode::CopyTo(target);
    target->cdata = cdata;
}

// From src/ThirdParty_PhysX/0x008D61D0_FUN_008D61D0.cpp
// FUNCTION: 0x008D61D0
void NXU::TiXmlUnknown::CopyTo(TiXmlUnknown *target) const
{
    TiXmlNode::CopyTo(target);
}
