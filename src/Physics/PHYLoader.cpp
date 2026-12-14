// The original translation unit of the object 0x00589CB0..0x0058C080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#include "GraphicsStructures/PHYTypes.h"
#include "GraphicsStructures/PHYLoader.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include "Gff4/StructReader.h"
#include "Gff4/FieldIds.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include "Gff4/ReadList.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "GraphicsStructures/PHYBuilder.h"
#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "GraphicsStructures/ZeroVector4.h"
#include "Physics/MemoryStream.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include <limits>
#include <string.h>

extern template void ECBase::PoolString::resize(ECBase::PoolString::size_type);

extern ECBase::ECString g_mmhExtension;
extern const unsigned int DAT_00AF046C;

namespace
{
enum PhyLabel
{
    kNode = 0x65646f6e,            // "node"
    kMesh = 0x6868736d,            // "mshh"
    kCollisionObject = 0x6a626f63, // "cobj"
    kJoint = 0x20746e6a,           // "jnt "
    kShape = 0x70616873            // "shap"
};
} // namespace

namespace Gff4
{
// FUNCTION: 0x00589CB0
template <class V> V *__cdecl CopyFloatVector4At(V *__restrict dst, const char *data, int offset)
{
    const float *src = reinterpret_cast<const float *>(data + offset);
    dst->x = src[0];
    dst->y = src[1];
    dst->z = src[2];
    dst->w = src[3];
    return dst;
}

template Quaternion *CopyFloatVector4At(Quaternion *__restrict dst, const char *data, int offset);
template Math::Vector4f *CopyFloatVector4At(Math::Vector4f *__restrict dst, const char *data, int offset);

// FUNCTION: 0x00589CE0
Quaternion *__cdecl ReadFloatVector4At(Quaternion *out, const char *data, int offset)
{
    CopyFloatVector4At(out, data, offset);
    return out;
}

} // namespace Gff4

// FUNCTION: 0x00589D00
Quaternion *Gff4::StructReader::ReadFloatVector4(Quaternion *out, Field *field, const Quaternion *defaultValue)
{
    if (field != 0)
    {
        Gff4::ImageView buf;
        Gff4::FileHeader *p = GetQword_0x0(&buf)->data;
        const char *data = p->Data();
        int offset = field->offset + (dataPtr - data);
        ReadFloatVector4At(out, data, offset);
        return out;
    }
    *out = *defaultValue;
    return out;
}

// FUNCTION: 0x00589D70
Quaternion *Gff4::StructReader::ReadFloatVector4ById(Quaternion *out, unsigned int id, const Quaternion *defaultValue)
{
    ReadFloatVector4(out, GetTemplateView().FindFieldById(id), defaultValue);
    return out;
}

static inline void ReadPhyStruct(Gff4::StructReader *reader, unsigned id, Gff4::StructReader &out)
{
    Gff4::GenericRef value;
    reader->GetValueRefById(&value, id);
    Gff4::GenericRef ref;
    ref.image = value.image;
    ref.imageSize = value.imageSize;
    ref.typeIndex = value.typeIndex & 0xffff;
    ref.a = value.a;
    ref.GetStructReader(&out);
}

static inline void ReadPhyListEntry(Gff4::GenericRef &ref, const Gff4::ListPtr &list,
                                    const Gff4::GenericListEntry &entry)
{
    unsigned offset;
    memcpy(&offset, &entry.offset, sizeof(offset));
    ref.image = list.image;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = entry.type;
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
    const unsigned count = list.Count();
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
        Quaternion defRot(0.0f, 0.0f, 0.0f, 1.0f);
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
    ReadPhyStruct(reader, Gff4::FieldId::MMHShapeTypeStruct, shape);
    switch (type)
    {
    case kBoxShape: {
        Math::Vector4f dimensions;
        const Math::Vector4f fallback(0.0f, 0.0f, 0.0f);
        shape.ReadFloatVector3ById(&dimensions, Gff4::FieldId::MMHShapeBoxDim, &fallback.x);
        part->SetShapeBoxDimensions(dimensions.x, dimensions.y, dimensions.z);
        break;
    }
    case kCapsuleShape: {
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
    case kSphereShape: {
        float radius = 0.0f;
        part->SetShapeRadius(shape.ReadFloatById(Gff4::FieldId::MMHShapeRadius, &radius));
        break;
    }
    case kMeshShape: {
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
    case kConvexShape:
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
inline void ReadJointVector(Gff4::StructReader &reader, unsigned id, const Vector3f &initial, Vector3f &out)
{
    Math::Vector4f value;
    reader.ReadFloatVector3(&value, FindField(reader, id), &initial.x);
    out.simd = value.v;
}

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

// FUNCTION: 0x00ACFEC0 `dynamic initializer for 's_unlimited''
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

    unsigned int defaultType = kCylindricalJoint;
    unsigned int jointType = reader->ReadDword(FindField(*reader, Gff4::FieldId::MMHJointType), &defaultType);
    part->SetJointType(jointType);
    part->SetJointTarget(targetName.c_str());

    ReadJointVector(*reader, Gff4::FieldId::MMHJointLocalNormal1, Vector3f::UnitX(), vec1);
    ReadJointVector(*reader, Gff4::FieldId::MMHJointLocalNormal2, Vector3f::UnitX(), vec2);
    part->SetJointLocalNormals(&vec1, &vec2);

    ReadJointVector(*reader, Gff4::FieldId::MMHJointLocalAnchor1, Vector3f::Zero(), vec1);
    ReadJointVector(*reader, Gff4::FieldId::MMHJointLocalAnchor2, Vector3f::Zero(), vec2);
    part->SetJointLocalAnchors(&vec1, &vec2);

    ReadJointVector(*reader, Gff4::FieldId::MMHJointLocalAxis1, Vector3f::UnitZ(), vec1);
    ReadJointVector(*reader, Gff4::FieldId::MMHJointLocalAxis2, Vector3f::UnitZ(), vec2);
    part->SetJointLocalAxes(&vec1, &vec2);

    part->SetJointMaxForce(ReadJointMaximum(reader, Gff4::FieldId::MMHJointMaxForce, s_unlimited));
    part->SetJointMaxTorque(ReadJointMaximum(reader, Gff4::FieldId::MMHJointMaxTorque, s_unlimited));
    {
        unsigned char collDef = 1;
        Gff4::Field *f = FindField(*reader, Gff4::FieldId::MMHJointCollisionEnabled);
        unsigned char collide = reader->ReadByte(f, &collDef);
        part->SetJointCollisionEnabled(collide != 0);
    }

    ReadPhyStruct(reader, Gff4::FieldId::MMHJointTypeStruct, jointData);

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
    Math::Vector4f distanceSpring, pulley1, pulley2, revoluteLimitLow, revoluteLimitHigh, revoluteSpring;
    Math::Vector4f swingAxis, sphericalTwistLow, sphericalTwistHigh, sphericalSwingLimit, sphericalTwistSpring;
    switch (jointType)
    {
    case kD6Joint: {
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

        Math::Vector4f linearLimit;
        part->SetD6LinearLimit(*jointData.ReadFloatVector4ById(&linearLimit, Gff4::FieldId::MMHJoint6dofLinearLimit,
                                                               &GetZeroVector4()->x));

        Math::Vector4f swing1Limit;
        limitA =
            *jointData.ReadFloatVector4ById(&swing1Limit, Gff4::FieldId::MMHJoint6dofSwing1Limit, &GetZeroVector4()->x);
        Math::Vector4f swing2Limit;
        limitB =
            *jointData.ReadFloatVector4ById(&swing2Limit, Gff4::FieldId::MMHJoint6dofSwing2Limit, &GetZeroVector4()->x);
        part->SetD6SwingLimits(limitA, limitB);

        Math::Vector4f twistLimitLow;
        limitA = *jointData.ReadFloatVector4ById(&twistLimitLow, Gff4::FieldId::MMHJoint6dofTwistLimitLow,
                                                 &GetZeroVector4()->x);
        Math::Vector4f twistLimitHigh;
        limitB = *jointData.ReadFloatVector4ById(&twistLimitHigh, Gff4::FieldId::MMHJoint6dofTwistLimitHigh,
                                                 &GetZeroVector4()->x);
        part->SetD6TwistLimits(limitA, limitB);

        {
            Quaternion defOrient(0.0f, 0.0f, 0.0f, 1.0f);
            Quaternion orientation;
            part->SetD6DriveOrientation(
                *jointData.ReadFloatVector4ById(&orientation, Gff4::FieldId::MMHJoint6dofDriveOrientation, &defOrient));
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
        Math::Vector4f drivePosition;
        part->SetD6DrivePosition(
            *(jointData.*readVec3)(&drivePosition, Gff4::FieldId::MMHJoint6dofDrivePosition, &Vector3f::Zero().x));
        Math::Vector4f linearVelocity;
        part->SetD6DriveLinearVelocity(*(jointData.*readVec3)(
            &linearVelocity, Gff4::FieldId::MMHJoint6dofDriveLinearVelocity, &Vector3f::Zero().x));
        Math::Vector4f angularVelocity;
        part->SetD6DriveAngularVelocity(*(jointData.*readVec3)(
            &angularVelocity, Gff4::FieldId::MMHJoint6dofDriveAngularVelocity, &Vector3f::Zero().x));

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

    case kDistanceJoint: {
        float minDist = ReadFloatById(jointData, Gff4::FieldId::MMHJointDistanceMinDistance, 0.0f);
        float maxDist = ReadFloatById(jointData, Gff4::FieldId::MMHJointDistanceMaxDistance, 0.0f);
        part->SetDistanceLimits(minDist, maxDist);
        {
            unsigned int def = 0;
            part->SetDistanceFlags(jointData.ReadDwordById(Gff4::FieldId::MMHJointDistanceDistanceFlags, &def));
        }
        part->SetDistanceSpring(
            *(jointData.*readVec3)(&distanceSpring, Gff4::FieldId::MMHJointDistanceSpring, &Vector3f::Zero().x));
        break;
    }

    case kPulleyJoint: {
        Vector3f p1;
        Vector3f p2;
        p1.simd = (jointData.*readVec3)(&pulley1, Gff4::FieldId::MMHJointPulleyPulley1, &Vector3f::Zero().x)->v;
        p2.simd = (jointData.*readVec3)(&pulley2, Gff4::FieldId::MMHJointPulleyPulley2, &Vector3f::Zero().x)->v;
        part->SetPulleyPoints(&p1, &p2);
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

    case kRevoluteJoint: {
        Vector3f lim1;
        Vector3f lim2;
        lim1.simd =
            (jointData.*readVec3)(&revoluteLimitLow, Gff4::FieldId::MMHJointRevoluteLimitLow, &Vector3f::UnitZ().x)->v;
        lim2.simd =
            (jointData.*readVec3)(&revoluteLimitHigh, Gff4::FieldId::MMHJointRevoluteLimitHigh, &Vector3f::UnitZ().x)
                ->v;
        part->SetRevoluteLimits(&lim1, &lim2);
        fltA = ReadFloatById(jointData, Gff4::FieldId::MMHJointRevoluteProjectionDistance, 1.0f);
        motorOrAngle = ReadFloatById(jointData, Gff4::FieldId::MMHJointRevoluteProjectionAngle, 0.0872664f);
        unsigned int projMode = ReadUIntById(jointData, Gff4::FieldId::MMHJointRevoluteProjectionMode, 0);
        part->SetRevoluteProjection(projMode, fltA, motorOrAngle);
        {
            unsigned int def = 0;
            part->SetRevoluteFlags(jointData.ReadDwordById(Gff4::FieldId::MMHJointRevoluteRevoluteFlags, &def));
        }
        part->SetRevoluteSpring(
            *(jointData.*readVec3)(&revoluteSpring, Gff4::FieldId::MMHJointRevoluteSpring, &Vector3f::Zero().x));
        fltD = jointData.ReadFloatById(Gff4::FieldId::MMHJointRevoluteMotorVelTarget, &s_unlimited);
        motorOrAngle = ReadFloatById(jointData, Gff4::FieldId::MMHJointRevoluteMotorMaxForce, 0.0f);
        unsigned char spinDef = 0;
        bool freeSpin = jointData.ReadByteById(Gff4::FieldId::MMHJointRevoluteMotorFreeSpin, &spinDef) != 0;
        part->SetRevoluteMotor(fltD, motorOrAngle, freeSpin);
        break;
    }

    case kSphericalJoint: {
        Vector3f t1;
        Vector3f t2;
        part->SetSphericalSwingAxis(
            *(jointData.*readVec3)(&swingAxis, Gff4::FieldId::MMHJointSphericalSwingAxis, &Vector3f::UnitZ().x));
        float projDist = ReadFloatById(jointData, Gff4::FieldId::MMHJointSphericalProjectionDistance, 1.0f);
        t1.simd = (jointData.*readVec3)(&sphericalTwistLow, Gff4::FieldId::MMHJointSphericalTwistLimitLow,
                                        &Vector3f::UnitZ().x)
                      ->v;
        t2.simd = (jointData.*readVec3)(&sphericalTwistHigh, Gff4::FieldId::MMHJointSphericalTwistLimitHigh,
                                        &Vector3f::UnitZ().x)
                      ->v;
        part->SetSphericalTwistLimits(&t1, &t2);
        part->SetSphericalSwingLimit(*(jointData.*readVec3)(
            &sphericalSwingLimit, Gff4::FieldId::MMHJointSphericalSwingLimit, &Vector3f::UnitZ().x));
        part->SetSphericalTwistSpring(*(jointData.*readVec3)(
            &sphericalTwistSpring, Gff4::FieldId::MMHJointSphericalTwistSwing, &Vector3f::Zero().x));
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

    case kCylindricalJoint:
    case kFixedJoint:
    case kPointInPlaneJoint:
    case kPointOnLineJoint:
    case kPrismaticJoint:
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
        const unsigned offset = ReadListOffset(*this, f);
        if (offset != ~0u)
        {
            FileHeader *h = image;
            const char *data = h->Data();
            out->list = ListPointer::HeaderAt(data, offset);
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
        const Gff4::GenericListEntry &entry = listRef.Entries()[i];
        Gff4::GenericRef genericRef;
        ReadPhyListEntry(genericRef, listRef, entry);
        Gff4::StructReader child;
        genericRef.GetStructReader(&child);
        const int label = child.GetTemplateView().GetLabel();
        switch (label)
        {
        case kJoint:
            ReadPHYJoint(&child);
            break;
        case kShape:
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

static inline void ReadPhyChildRef(Gff4::GenericRef &ref, const Gff4::ListPtr &list, unsigned index)
{
    const unsigned type = list.list[1 + 2 * index];
    const unsigned offset = list.list[2 + 2 * index];
    const unsigned typeIndex = type & 0xffff;
    ref.image = list.image;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = typeIndex;
}

// FUNCTION: 0x0058BA10
void GraphicsStructures::PHYLoader::ReadPHYNode(Gff4::StructReader *reader)
{
    ECBase::ECString nodeName = reader->ReadWStringById(Gff4::FieldId::MMHName, ECBase::ECString());
    part->BeginNode(nodeName);

    Gff4::ListPtr listRef;
    reader->GetListPtrById(&listRef, Gff4::FieldId::MMHChildren);
    const unsigned count = listRef.Count();
    for (unsigned i = 0; i < count; ++i)
    {
        Gff4::GenericRef genericRef;
        ReadPhyChildRef(genericRef, listRef, i);
        Gff4::StructReader child;
        genericRef.GetStructReader(&child);
        const int label = child.GetTemplateView().GetLabel();
        if (label == kNode || label == kMesh)
        {
            ReadPHYNode(&child);
        }
        else if (label == kCollisionObject)
        {
            ReadPHYCollisionObject(&child);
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

    {
        float volume = 0.0f;
        Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::MMHObjectVolume);
        volume = reader->ReadFloat(field, &volume);
        part->SetObjectVolume(volume);
    }

    Gff4::ListPtr listRef;
    reader->GetListPtrById(&listRef, Gff4::FieldId::MMHChildren);
    const unsigned count = listRef.Count();
    for (unsigned i = 0; i < count; ++i)
    {
        Gff4::GenericRef childRef;
        ReadPhyChildRef(childRef, listRef, i);
        Gff4::StructReader child;
        childRef.GetStructReader(&child);
        const int label = child.GetTemplateView().GetLabel();
        if (label == kNode || label == kMesh)
        {
            ReadPHYNode(&child);
        }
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
