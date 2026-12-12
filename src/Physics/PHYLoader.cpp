// The original translation unit of the object 0x00589CB0..0x0058C080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#include "GraphicsStructures/PHYLoader.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "GraphicsStructures/PHYBuilder.h"
#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "GraphicsStructures/ZeroVector4.h"
#include "Physics/MemoryStream.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "dao_vc8_intrin.h"
#include <limits>
#include <string.h>

#pragma intrinsic(_WriteBarrier, _ReadWriteBarrier)

extern ECBase::ECString g_mmhExtension;
extern const unsigned int DAT_00AF046C;

namespace Gff4
{
inline GenericRef MakeRef(FileHeader *image, unsigned imageSize, unsigned offset, unsigned type)
{
    GenericRef ref;
    ref.imageSize = imageSize;
    ref.image = image;
    ref.a = offset;
    ref.typeIndex = type & 0xffff;
    return ref;
}

// FUNCTION: 0x00589CB0
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset)
{
    const float *src = reinterpret_cast<const float *>(static_cast<const char *>(data) + offset);
    float *__restrict dst = static_cast<float *>(out);
    float x = src[0];
    dst[0] = x;
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    return dst;
}

// FUNCTION: 0x00589CE0
void *__cdecl ReadFloatVector4At(void *out, void *data, int offset)
{
    CopyFloatVector4At(out, data, offset);
    return out;
}

} // namespace Gff4

// FUNCTION: 0x00589D00
Math::Vector4f *Gff4::StructReader::ReadFloatVector4(Math::Vector4f *out, Field *field, void *defaultValue)
{
    if (field != 0)
    {
        Gff4::ImageView buf;
        Gff4::FileHeader *p = GetQword_0x0(&buf)->data;
        char *data = reinterpret_cast<char *>(p) + p->dataOffset;
        int offset = field->offset + (dataPtr - data);
        ReadFloatVector4At(out, data, offset);
        return out;
    }
    const float *def = static_cast<const float *>(defaultValue);
    out->x = def[0];
    out->y = def[1];
    out->z = def[2];
    out->w = def[3];
    return out;
}

// FUNCTION: 0x00589D70
Math::Vector4f *Gff4::StructReader::ReadFloatVector4ById(void *out, unsigned int id, void *defaultValue)
{
    Gff4::TemplateView buf;
    Math::Vector4f *result = static_cast<Math::Vector4f *>(out);
    ReadFloatVector4(result, GetTemplateView(&buf)->FindFieldById(id), defaultValue);
    return result;
}

static inline void ReadPhyListEntry(Gff4::GenericRef &ref, const Gff4::ListPtr &list, const unsigned *entry)
{
    unsigned offset;
    memcpy(&offset, entry + 1, sizeof(offset));
    ref.image = list.image;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = static_cast<unsigned short>(entry[0]);
}

static inline float ReadPhyFloatField(Gff4::StructReader *reader, unsigned int id, float initial)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadFloat(field, &initial);
}

static inline unsigned int ReadPhyDwordField(Gff4::StructReader *reader, unsigned int id, unsigned int initial)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(field, &initial);
}

static inline unsigned char ReadPhyByteField(Gff4::StructReader *reader, unsigned int id)
{
    unsigned char initial = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, &initial);
}

static __forceinline void ReadPhyCookedData(GraphicsStructures::PHYLoader *loader, Gff4::StructReader &shape,
                                            Physics::MemoryStream *stream)
{
    Gff4::StructReader::ListPointer list;
    shape.GetListReaderById(&list, Gff4::FieldId::MMHShapeCookedDataStream);
    const char *base = list.data;
    const unsigned offset = list.offset;
    unsigned count;
    if (base != 0 && offset != 0xffffffff)
        count = *Gff4::StructReader::ListPointer::HeaderAt(base, offset);
    else
        count = 0;
    stream->storeBuffer(Gff4::StructReader::ListPointer::EntriesAt<unsigned char>(base, offset), count);
    loader->part->SetShapeCookedData(stream);
}

// FUNCTION: 0x00589DB0
void GraphicsStructures::PHYLoader::ReadPHYShape(Gff4::StructReader *reader)
{
    part->BeginShape();
    const unsigned int type = ReadPhyDwordField(reader, Gff4::FieldId::MMHShapeType, 0);
    ECBase::ECString name = reader->ReadWStringById(Gff4::FieldId::MMHShapeName, ECBase::ECString());
    Math::Vector4f position;
    {
        Math::Vector4f fallback(0.0f, 0.0f, 0.0f, 1.0f);
        reader->ReadFloatVector4(&position, reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHShapePosition),
                                 &fallback.x);
    }
    Quaternion rotation;
    {
        Math::Vector4f defRot(0.0f, 0.0f, 0.0f, 1.0f);
        reader->ReadFloatVector4ById(&rotation, Gff4::FieldId::MMHShapeRotation, &defRot);
    }
    ECBase::ECString materialName = reader->ReadWStringById(Gff4::FieldId::MMHShapePmatName, ECBase::ECString());
    const float volume = ReadPhyFloatField(reader, Gff4::FieldId::MMHShapeVolume, 0.0f);
    const unsigned int collisionGroup = ReadPhyDwordField(reader, Gff4::FieldId::MMHCollisionGroup, 0x1f);
    const bool allowEmitterSpawn = ReadPhyByteField(reader, Gff4::FieldId::MMHShapeAllowEmitterSpawn) != 0;

    unsigned int mask = ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskAll) ? 0xffffffff : 0;
    ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskNone);
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskItems) ? 0x1 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskCreatures) ? 0x2 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskPlaceables) ? 0x4 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskTriggers) ? 0x8 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskStaticGeometry) ? 0x20 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskNonwalkable) ? 0x1000000 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskWalkable) ? 0x2000000 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskWater) ? 0x100 : 0;
    mask |= ReadPhyByteField(reader, Gff4::FieldId::MMHShapeCollisionMaskTerrainWall) ? 0x10000 : 0;
    if (mask != 0)
    {
        mask |= 0x80000000;
    }
    const bool fadeable = ReadPhyByteField(reader, Gff4::FieldId::MMHShapeFadeable) != 0;
    if (!fadeable && (mask & 0x20))
    {
        mask |= 0x2000;
    }

    part->SetShapeType(type);
    part->SetShapeName(name.c_str());
    part->SetShapePose(&position, &rotation);
    part->SetShapePhysicsMaterialName(materialName.c_str());
    part->SetShapeVolume(volume);
    part->SetShapeCollisionGroup(collisionGroup);
    part->SetShapeAllowEmitterSpawn(allowEmitterSpawn);
    part->SetShapeCollisionMask(mask);
    part->SetShapeFadeable(fadeable);

    Gff4::StructReader shape;
    {
        Gff4::GenericRef value;
        reader->GetValueRefById(&value, Gff4::FieldId::MMHShapeTypeStruct);
        Gff4::GenericRef ref;
        ref.image = value.image;
        ref.imageSize = value.imageSize;
        ref.typeIndex = static_cast<unsigned short>(value.typeIndex);
        ref.a = value.a;
        ref.GetStructReader(&shape);
    }
    switch (type)
    {
    case 2: {
        Math::Vector4f dimensions;
        const Math::Vector4f fallback(0.0f, 0.0f, 0.0f);
        shape.ReadFloatVector3ById(&dimensions, Gff4::FieldId::MMHShapeBoxDim, &fallback.x);
        part->SetShapeBoxDimensions(dimensions.x, dimensions.y, dimensions.z);
        break;
    }
    case 3: {
        {
            float radius = 0.0f;
            part->SetShapeRadius(shape.ReadFloatById(Gff4::FieldId::MMHShapeRadius, &radius));
        }
        {
            float height = 0.0f;
            part->SetShapeHeight(shape.ReadFloatById(Gff4::FieldId::MMHShapeHeight, &height));
        }
        break;
    }
    case 1: {
        float radius = 0.0f;
        part->SetShapeRadius(shape.ReadFloatById(Gff4::FieldId::MMHShapeRadius, &radius));
        break;
    }
    case 5: {
        {
            unsigned int axis = 0;
            part->SetShapeMeshHeightFieldAxis(shape.ReadDwordById(Gff4::FieldId::MMHShapeMeshHeightFieldAxis, &axis));
        }
        {
            float extent = 0.0f;
            part->SetShapeMeshHeightFieldExtent(
                shape.ReadFloatById(Gff4::FieldId::MMHShapeMeshHeightFieldExtent, &extent));
        }
        ReadPhyCookedData(this, shape, new Physics::MemoryStream());
        break;
    }
    case 4:
        ReadPhyCookedData(this, shape, new Physics::MemoryStream());
        break;
    default:
        part->CancelShape();
        return;
    }
    part->AddShape();
}

namespace
{
inline float ReadJointMaximum(Gff4::StructReader *r, unsigned int id, float &def)
{
    Gff4::Field *f = FindField(*r, id);
    return r->ReadFloat(f, &def);
}

inline unsigned int ReadUIntById(Gff4::StructReader &r, unsigned int id, unsigned int def)
{
    return r.ReadDwordById(id, &def);
}

inline float ReadFloatById(Gff4::StructReader &r, unsigned int id, float def)
{
    return r.ReadFloatById(id, &def);
}

} // namespace

// The GFF reader takes a mutable default pointer and only reads its components.
static __forceinline const Math::Vector4f &ReadJointLimit(Gff4::StructReader &reader, Math::Vector4f &out, unsigned id,
                                                          const Math::Vector4f *fallback)
{
    return *reader.ReadFloatVector4ById(&out, id, const_cast<float *>(&fallback->x));
}

static float s_unlimited = std::numeric_limits<float>::infinity();

// FUNCTION: 0x0058A550
void GraphicsStructures::PHYLoader::ReadPHYJoint(Gff4::StructReader *reader)
{
    part->BeginJoint();

    ECBase::ECString targetName;
    Vector3f vec1;
    Vector3f vec2;
    Gff4::StructReader jointData;

    targetName = reader->ReadWStringById(Gff4::FieldId::MMHJointTarget, ECBase::ECString());

    unsigned int defaultType = 0;
    unsigned int jointType = reader->ReadDword(FindField(*reader, Gff4::FieldId::MMHJointType), &defaultType);
    part->SetJointType(jointType);
    part->SetJointTarget(targetName.c_str());

    {
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp, FindField(*reader, Gff4::FieldId::MMHJointLocalNormal1), &Vector3f::UnitX().x);
        vec1.simd = tmp.v;
    }
    {
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp, FindField(*reader, Gff4::FieldId::MMHJointLocalNormal2), &Vector3f::UnitX().x);
        vec2.simd = tmp.v;
    }
    part->SetJointLocalNormals(&vec1, &vec2);

    {
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp, FindField(*reader, Gff4::FieldId::MMHJointLocalAnchor1), &Vector3f::Zero().x);
        vec1.simd = tmp.v;
    }
    {
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp, FindField(*reader, Gff4::FieldId::MMHJointLocalAnchor2), &Vector3f::Zero().x);
        vec2.simd = tmp.v;
    }
    part->SetJointLocalAnchors(&vec1, &vec2);

    {
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp, FindField(*reader, Gff4::FieldId::MMHJointLocalAxis1), &Vector3f::UnitZ().x);
        vec1.simd = tmp.v;
    }
    {
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp, FindField(*reader, Gff4::FieldId::MMHJointLocalAxis2), &Vector3f::UnitZ().x);
        vec2.simd = tmp.v;
    }
    part->SetJointLocalAxes(&vec1, &vec2);

    part->SetJointMaxForce(ReadJointMaximum(reader, Gff4::FieldId::MMHJointMaxForce, s_unlimited));
    part->SetJointMaxTorque(ReadJointMaximum(reader, Gff4::FieldId::MMHJointMaxTorque, s_unlimited));
    {
        unsigned char collDef = 1;
        Gff4::Field *f = FindField(*reader, Gff4::FieldId::MMHJointCollisionEnabled);
        unsigned char collide = reader->ReadByte(f, &collDef);
        part->SetJointCollisionEnabled(collide != 0);
    }

    {
        Gff4::GenericRef tmpRef;
        reader->GetValueRefById(&tmpRef, Gff4::FieldId::MMHJointTypeStruct);
        Gff4::GenericRef jointRef;
        jointRef.image = tmpRef.image;
        jointRef.imageSize = tmpRef.imageSize;
        jointRef.typeIndex = static_cast<unsigned short>(tmpRef.typeIndex);
        jointRef.a = tmpRef.a;
        jointRef.GetStructReader(&jointData);
    }

    // Scratch values shared by the joint-type cases below (drive, motor and projection settings).
    unsigned int driveType;
    float fltB;
    float fltC;
    float fltA;
    float motorOrAngle;
    float fltD;
    // Calling through the exact member type keeps each vector result in its own slot.
    typedef Math::Vector4f *(Gff4::StructReader::*ReadVec3Fn)(Math::Vector4f *, int, const float *);
    const ReadVec3Fn readVec3 = &Gff4::StructReader::ReadFloatVector3ById;
    switch (jointType)
    {
    case 1: {
        Math::Vector4f limitA(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f limitB(0.0f, 0.0f, 0.0f, 1.0f);

        unsigned int x = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofXMotion, 2);
        unsigned int y = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofYMotion, 2);
        unsigned int z = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofZMotion, 2);
        part->SetD6LinearMotion(x, y, z);

        x = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofSwing1Motion, 2);
        y = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofSwing2Motion, 2);
        part->SetD6SwingMotion(x, y);

        {
            unsigned int def = 2;
            part->SetD6TwistMotionOrDistanceFlags(
                jointData.ReadDwordById(Gff4::FieldId::MMHJoint6dofTwistMotion, &def));
        }

        Math::Vector4f tmp1;
        part->SetD6LinearLimit(*jointData.ReadFloatVector4ById(&tmp1, Gff4::FieldId::MMHJoint6dofLinearLimit,
                                                               const_cast<float *>(&GetZeroVector4()->x)));

        Math::Vector4f tmp2;
        limitA = ReadJointLimit(jointData, tmp2, Gff4::FieldId::MMHJoint6dofSwing1Limit, GetZeroVector4());
        Math::Vector4f tmp3;
        limitB = ReadJointLimit(jointData, tmp3, Gff4::FieldId::MMHJoint6dofSwing2Limit, GetZeroVector4());
        part->SetD6SwingLimits(&limitA.x, &limitB.x);

        Math::Vector4f tmp4;
        limitA = ReadJointLimit(jointData, tmp4, Gff4::FieldId::MMHJoint6dofTwistLimitLow, GetZeroVector4());
        Math::Vector4f tmp5;
        limitB = ReadJointLimit(jointData, tmp5, Gff4::FieldId::MMHJoint6dofTwistLimitHigh, GetZeroVector4());
        part->SetD6TwistLimits(&limitA.x, &limitB.x);

        Math::Vector4f defOrient(0.0f, 0.0f, 0.0f, 1.0f);
        {
            Quaternion tmp;
            part->SetD6DriveOrientation(*reinterpret_cast<Quaternion *>(
                jointData.ReadFloatVector4ById(&tmp, Gff4::FieldId::MMHJoint6dofDriveOrientation, &defOrient)));
        }

        driveType = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofDriveXDriveType, 0);
        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveXDriveSpring, 0.0f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveXDriveDamping, 0.0f);
        fltA = jointData.ReadFloatById(Gff4::FieldId::MMHJoint6dofDriveXDriveForceLimit, &s_unlimited);
        part->SetD6Drive(0, driveType, fltB, fltC, fltA);
        driveType = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofDriveYDriveType, 0);
        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveYDriveSpring, 0.0f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveYDriveDamping, 0.0f);
        fltA = jointData.ReadFloatById(Gff4::FieldId::MMHJoint6dofDriveYDriveForceLimit, &s_unlimited);
        part->SetD6Drive(1, driveType, fltB, fltC, fltA);
        driveType = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofDriveZDriveType, 0);
        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveZDriveSpring, 0.0f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveZDriveDamping, 0.0f);
        fltA = jointData.ReadFloatById(Gff4::FieldId::MMHJoint6dofDriveZDriveForceLimit, &s_unlimited);
        part->SetD6Drive(2, driveType, fltB, fltC, fltA);
        driveType = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofDriveSwingDriveType, 0);
        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveSwingDriveSpring, 0.0f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveSwingDriveDamping, 0.0f);
        fltA = jointData.ReadFloatById(Gff4::FieldId::MMHJoint6dofDriveSwingDriveForceLimit, &s_unlimited);
        part->SetD6Drive(3, driveType, fltB, fltC, fltA);
        driveType = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofDriveTwistDriveType, 0);
        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveTwistDriveSpring, 0.0f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveTwistDriveDamping, 0.0f);
        fltA = jointData.ReadFloatById(Gff4::FieldId::MMHJoint6dofDriveTwistDriveForceLimit, &s_unlimited);
        part->SetD6Drive(4, driveType, fltB, fltC, fltA);
        driveType = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofDriveSlerpDriveType, 0);
        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveSlerpDriveSpring, 0.0f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofDriveSlerpDriveDamping, 0.0f);
        fltA = jointData.ReadFloatById(Gff4::FieldId::MMHJoint6dofDriveSlerpDriveForceLimit, &s_unlimited);
        part->SetD6Drive(5, driveType, fltB, fltC, fltA);

        part->SetD6DrivePosition(
            *(jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJoint6dofDrivePosition, &Vector3f::Zero().x));
        part->SetD6DriveLinearVelocity(*(jointData.*readVec3)(
            &Math::Vector4f(), Gff4::FieldId::MMHJoint6dofDriveLinearVelocity, &Vector3f::Zero().x));
        part->SetD6DriveAngularVelocity(*(jointData.*readVec3)(
            &Math::Vector4f(), Gff4::FieldId::MMHJoint6dofDriveAngularVelocity, &Vector3f::Zero().x));

        fltB = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofProjectionDistance, 0.1f);
        fltC = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofProjectionAngle, 0.0872664f);
        float gearRatio = ReadFloatById(jointData, Gff4::FieldId::MMHJoint6dofGearRatio, 1.0f);
        unsigned int projMode = ReadUIntById(jointData, Gff4::FieldId::MMHJoint6dofProjectionMode, 0);
        part->SetD6Projection(projMode, fltB, fltC);
        part->SetD6GearRatio(gearRatio);
        {
            unsigned int def = 0;
            part->SetD6Flags(jointData.ReadDwordById(Gff4::FieldId::MMHJoint6dofD6Flags, &def));
        }
        break;
    }

    case 2: {
        float minDist = ReadFloatById(jointData, Gff4::FieldId::MMHJointDistanceMinDistance, 0.0f);
        float maxDist = ReadFloatById(jointData, Gff4::FieldId::MMHJointDistanceMaxDistance, 0.0f);
        part->SetDistanceLimits(minDist, maxDist);
        {
            unsigned int def = 0;
            part->SetDistanceFlags(jointData.ReadDwordById(Gff4::FieldId::MMHJointDistanceDistanceFlags, &def));
        }
        part->SetDistanceSpring(
            *(jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointDistanceSpring, &Vector3f::Zero().x));
        break;
    }

    case 7: {
        Vector3f p1;
        Vector3f p2;
        p1.simd =
            (jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointPulleyPulley1, &Vector3f::Zero().x)->v;
        p2.simd =
            (jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointPulleyPulley2, &Vector3f::Zero().x)->v;
        part->SetPulleyPoints(&p1.simd, &p2.simd);
        {
            float def = 0.0f;
            part->SetPulleyDistance(jointData.ReadFloatById(Gff4::FieldId::MMHJointPulleyDistance, &def));
        }
        {
            float def = 1.0f;
            part->SetPulleyStiffness(jointData.ReadFloatById(Gff4::FieldId::MMHJointPulleyStiffness, &def));
        }
        {
            float def = 1.0f;
            part->SetPulleyRatio(jointData.ReadFloatById(Gff4::FieldId::MMHJointPulleyRatio, &def));
        }
        float velocity = jointData.ReadFloatById(Gff4::FieldId::MMHJointPulleyMotorVelTarget, &s_unlimited);
        fltD = ReadFloatById(jointData, Gff4::FieldId::MMHJointPulleyMotorMaxForce, 0.0f);
        unsigned char spinDef = 0;
        bool freeSpin = jointData.ReadByteById(Gff4::FieldId::MMHJointPulleyMotorFreeSpin, &spinDef) != 0;
        part->SetPulleyMotor(velocity, fltD, freeSpin);
        {
            unsigned int def = 0;
            part->SetPulleyFlags(jointData.ReadDwordById(Gff4::FieldId::MMHJointPulleyPulleyFlags, &def));
        }
        break;
    }

    case 8: {
        Vector3f lim1;
        Vector3f lim2;
        lim1.simd =
            (jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointRevoluteLimitLow, &Vector3f::UnitZ().x)->v;
        lim2.simd =
            (jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointRevoluteLimitHigh, &Vector3f::UnitZ().x)->v;
        part->SetRevoluteLimits(&lim1.x, &lim2.x);
        fltA = ReadFloatById(jointData, Gff4::FieldId::MMHJointRevoluteProjectionDistance, 1.0f);
        motorOrAngle = ReadFloatById(jointData, Gff4::FieldId::MMHJointRevoluteProjectionAngle, 0.0872664f);
        unsigned int projMode = ReadUIntById(jointData, Gff4::FieldId::MMHJointRevoluteProjectionMode, 0);
        part->SetRevoluteProjection(projMode, fltA, motorOrAngle);
        {
            unsigned int def = 0;
            part->SetRevoluteFlags(jointData.ReadDwordById(Gff4::FieldId::MMHJointRevoluteRevoluteFlags, &def));
        }
        part->SetRevoluteSpring(
            *(jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointRevoluteSpring, &Vector3f::Zero().x));
        fltD = jointData.ReadFloatById(Gff4::FieldId::MMHJointRevoluteMotorVelTarget, &s_unlimited);
        motorOrAngle = ReadFloatById(jointData, Gff4::FieldId::MMHJointRevoluteMotorMaxForce, 0.0f);
        unsigned char spinDef = 0;
        bool freeSpin = jointData.ReadByteById(Gff4::FieldId::MMHJointRevoluteMotorFreeSpin, &spinDef) != 0;
        part->SetRevoluteMotor(fltD, motorOrAngle, freeSpin);
        break;
    }

    case 9: {
        Vector3f t1;
        Vector3f t2;
        part->SetSphericalSwingAxis(
            *(jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointSphericalSwingAxis, &Vector3f::UnitZ().x));
        float projDist = ReadFloatById(jointData, Gff4::FieldId::MMHJointSphericalProjectionDistance, 1.0f);
        t1.simd = (jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointSphericalTwistLimitLow,
                                        &Vector3f::UnitZ().x)
                      ->v;
        t2.simd = (jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointSphericalTwistLimitHigh,
                                        &Vector3f::UnitZ().x)
                      ->v;
        part->SetSphericalTwistLimits(&t1.x, &t2.x);
        part->SetSphericalSwingLimit(*(jointData.*readVec3)(
            &Math::Vector4f(), Gff4::FieldId::MMHJointSphericalSwingLimit, &Vector3f::UnitZ().x));
        part->SetSphericalTwistSpring(
            *(jointData.*readVec3)(&Math::Vector4f(), Gff4::FieldId::MMHJointSphericalTwistSwing, &Vector3f::Zero().x));
        part->SetSphericalSwingSpring(*(jointData.*readVec3)(
            &Math::Vector4f(), Gff4::FieldId::MMHJointSphericalSwingSpring, &Vector3f::Zero().x));
        part->SetSphericalJointSpring(*(jointData.*readVec3)(
            &Math::Vector4f(), Gff4::FieldId::MMHJointSphericalJointSpring, &Vector3f::Zero().x));
        {
            unsigned int def = 0;
            part->SetSphericalProjectionMode(
                projDist, jointData.ReadDwordById(Gff4::FieldId::MMHJointSphericalProjectionMode, &def));
        }
        {
            unsigned int def = 0;
            part->SetSphericalFlags(jointData.ReadDwordById(Gff4::FieldId::MMHJointSphericalSphereFlags, &def));
        }
        break;
    }

    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
        break;

    default:
        part->CancelJoint();
        return;
    }
    part->AddJoint();
}

// FUNCTION: 0x0058B770
Gff4::ListPtr *Gff4::StructReader::GetListPtrById(Gff4::ListPtr *__restrict out, unsigned int id)
{
    Field *f = FindField(*this, id);
    if (f != 0)
    {
        int idx;
        memcpy(&idx, dataPtr + f->offset, sizeof(idx));
        if (idx != -1)
        {
            FileHeader *h = image;
            const char *data = reinterpret_cast<const char *>(h) + h->dataOffset;
            out->list = ListPointer::HeaderAt(data, idx);
            out->image = h;
            out->imageSize = imageSize;
            return out;
        }
    }
    out->list = 0;
    out->image = 0;
    out->imageSize = 0;
    return out;
}

// FUNCTION: 0x0058B7E0
void GraphicsStructures::PHYLoader::ReadPHYCollisionObject(Gff4::StructReader *reader)
{
    const float density = ReadPhyFloatField(reader, Gff4::FieldId::MMHNodeCollisionObjDensity, 10.0f);
    const float volume = ReadPhyFloatField(reader, Gff4::FieldId::MMHCollisionObjectVolume, 0.0f);
    const unsigned int objectType = ReadPhyDwordField(reader, Gff4::FieldId::MMHNodeCollisionObjType, 0);
    const unsigned int collisionGroup = ReadPhyDwordField(reader, Gff4::FieldId::MMHCollisionGroup, 0);

    part->BeginCollisionObject();
    part->SetCollisionObjectDensity(density);
    part->SetCollisionObjectVolume(volume);
    part->SetCollisionObjectType(objectType);
    part->SetCollisionObjectCollisionGroup(collisionGroup);

    Gff4::ListPtr listRef;
    {
        Gff4::ListPtr output;
        reader->GetListPtrById(&output, Gff4::FieldId::MMHChildren);
        listRef = output;
    }
    const unsigned count = listRef.Count();
    for (unsigned i = 0; i < count; ++i)
    {
        const unsigned *entry = listRef.list + 1 + i * 2;
        Gff4::GenericRef genericRef;
        ReadPhyListEntry(genericRef, listRef, entry);
        Gff4::StructReader child;
        genericRef.GetStructReader(&child);
        const int label = child.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x20746e6a: // "jnt "
            ReadPHYJoint(&child);
            break;
        case 0x70616873: // "shap"
            ReadPHYShape(&child);
            break;
        }
    }
    part->EndCollisionObject();
}

namespace GraphicsStructures
{
// FUNCTION: 0x0058B9A0
PHYLoader::~PHYLoader()
{
    if (part)
    {
        delete part;
        part = 0;
    }
}

} // namespace GraphicsStructures

static inline unsigned ReadPhyNodeCount(const unsigned *p)
{
    _ReadWriteBarrier();
    return *p;
}

// FUNCTION: 0x0058BA10
void GraphicsStructures::PHYLoader::ReadPHYNode(Gff4::StructReader *reader)
{
    ECBase::ECString nodeName = reader->ReadWStringById(Gff4::FieldId::MMHName, ECBase::ECString());
    part->BeginNode(nodeName);

    union {
        Gff4::ListPtr listRef;
        Gff4::GenericRef genericRef;
    } ref;
    reader->GetListPtrById(&ref.listRef, Gff4::FieldId::MMHChildren);
    const volatile Gff4::ListPtr &children = ref.listRef;
    const unsigned *list = children.list;
    const unsigned count = list ? *list : 0;
    _WriteBarrier();
    if (count > 0)
    {
        const unsigned imageSize = ref.listRef.imageSize;
        Gff4::FileHeader *image = ref.listRef.image;
        const unsigned *offsetWord = list + 2;
        for (unsigned i = 0; i < ReadPhyNodeCount(&count); ++i)
        {
            ref.genericRef = Gff4::MakeRef(image, imageSize, *offsetWord, offsetWord[-1]);
            Gff4::StructReader child;
            ref.genericRef.GetStructReader(&child);
            const int label = child.GetTemplateView().GetLabel();
            if (label == 0x65646f6e || label == 0x6868736d)
            {
                ReadPHYNode(&child);
            }
            else if (label == 0x6a626f63)
            {
                ReadPHYCollisionObject(&child);
            }
            offsetWord += 2;
        }
    }
    part->EndNode();
}

// FUNCTION: 0x0058BB90
bool GraphicsStructures::PHYLoader::ReadPHYRoot(Gff4::StructReader *reader)
{
    ECBase::ECString name = reader->ReadWStringById(Gff4::FieldId::MMHName, ECBase::ECString());
    const unsigned extensionLength = g_mmhExtension.size();
    if (name.EndsWithNoCase(g_mmhExtension, extensionLength))
    {
        name.resize(name.size() - extensionLength);
    }
    part->BeginRoot(name.c_str());

    union {
        float volume;
        unsigned remaining;
    } state;
    {
        state.volume = 0.0f;
        Gff4::TemplateView view;
        Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::MMHObjectVolume);
        state.volume = reader->ReadFloat(field, &state.volume);
        part->SetObjectVolume(state.volume);
    }

    Gff4::ListPtr listRef;
    reader->GetListPtrById(&listRef, Gff4::FieldId::MMHChildren);
    const unsigned *list = listRef.list;
    const unsigned count = listRef.Count();
    _WriteBarrier();
    if (count > 0)
    {
        const unsigned imageSize = listRef.imageSize;
        Gff4::FileHeader *image = listRef.image;
        const unsigned *offsetWord = list + 2;
        state.remaining = count;
        do
        {
            Gff4::GenericRef childRef = Gff4::MakeRef(image, imageSize, *offsetWord, offsetWord[-1]);
            Gff4::StructReader child;
            childRef.GetStructReader(&child);
            Gff4::TemplateView view;
            const int label = child.GetTemplateView(&view)->GetLabel();
            if (label == 0x65646f6e || label == 0x6868736d)
            {
                ReadPHYNode(&child);
            }
            offsetWord += 2;
        } while (--state.remaining > 0);
    }
    return true;
}

// FUNCTION: 0x0058BD60
GraphicsStructures::PHYLoader::PHYLoader(Multithreading::SynchSafePointer<ObjectBlueprint> safePointer)
    : part(0), sync(safePointer)
{
}

// FUNCTION: 0x0058BDD0
bool GraphicsStructures::PHYLoader::LoadPHY(void *data, unsigned size, int type)
{
    if (part)
    {
        delete part;
    }
    if (type == 1)
    {
        PHYToBlueprintBuilder *p = new PHYToBlueprintBuilder();
        p->SetBlueprint(sync);
        part = p;
    }
    else if (type == 0)
    {
        part = new PHYToXMLBuilder();
    }
    Gff4::ImageView view(data, size);
    if (!view.IsValid())
    {
        return false;
    }
    Gff4::StructReader reader;
    view.GetRootStructReader(&reader);
    return ReadPHYRoot(&reader);
}

// FUNCTION: 0x0058BF00
bool GraphicsStructures::PHYLoader::LoadFromResource(const ECBase::ECString *name, int type)
{
    Resources res = Resources::Find(*name, DAT_00AF046C);
    if (res.resource != 0)
    {
        return LoadPHY(res.Data(), res.Size(), type);
    }
    return false;
}
