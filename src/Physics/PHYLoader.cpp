// The original translation unit of the object 0x00589C90..0x0058C080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Kept first. MorphNodeXMLBuilder::ReadNode (0x00588A60) passes VertexElement's constructor to the array-new helper,
// and VC8 orders two of its loads by that constructor's declaration number: it has to be 24..63 modulo 64. With nothing
// before this line it is always 32, whatever the other headers declare.
#include "GraphicsStructures/VertexElement.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "GraphicsStructures/Morph.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Graphics/MaterialObject.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "dao_vc8_intrin.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"

template <> inline ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *>::~ECDynArray()
{
}

template __declspec(noinline) void std::vector<GraphicsStructures::StreamDataXMLBuilder *>::_Tidy() throw();

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern GraphicsStructures::StreamDataXMLBuilder *DAT_00c32358;

extern ECBase::ECString g_morphNameAttribute;

static __forceinline GraphicsStructures::StreamDataXMLBuilder **LookupStream(
    ECBase::ECDynArray<GraphicsStructures::StreamDataXMLBuilder *> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
        return &arr.CheckedAt(i);
    return &DAT_00c32358;
}

#include "GraphicsStructures/PHYLoader.h"
#include "GraphicsStructures/PHYBuilder.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include "Resources.h" // verified class header (tools/adopt.py)
#include "Quaternion.h"
#include "Physics/MemoryStream.h"
#include "Math/Float4.h"
#include "GraphicsStructures/ZeroVector4.h"
#pragma intrinsic(_WriteBarrier, _ReadBarrier, _ReadWriteBarrier)

extern ECBase::ECString g_mmhExtension;

extern const unsigned int DAT_00AF046C;

inline Resources::~Resources()
{
    Release();
}

namespace Gff4
{
__forceinline GenericRef MakeRef(Block *block, unsigned imageSize, unsigned offset, unsigned type)
{
    GenericRef ref;
    ref.imageSize = imageSize;
    ref.block = block;
    ref.a = offset;
    ref.typeIndex = type & 0xffff;
    return ref;
}

} // namespace Gff4

namespace
{
class RootName
{
  public:
    __forceinline explicit RootName(Gff4::StructReader &reader, const ECBase::ECString &fallback = ECBase::ECString())
    {
        typedef void *(Gff4::StructReader::*ReadWStringInto)(void *, unsigned int, const ECBase::ECString &);
        ReadWStringInto fn = reinterpret_cast<ReadWStringInto>(
            static_cast<ECBase::ECString (Gff4::StructReader::*)(unsigned int, const ECBase::ECString &)>(
                &Gff4::StructReader::ReadWStringById));
        (reader.*fn)(storage, 6000, fallback);
    }

    __forceinline ~RootName()
    {
        Get().~ECString();
    }
    __forceinline ECBase::ECString &Get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }

  private:
    RootName(const RootName &);
    RootName &operator=(const RootName &);
    __declspec(align(4)) unsigned char storage[sizeof(ECBase::ECString)];
};

} // namespace

using GraphicsStructures::PHYLoader;

// From src/Physics/0x0058B9A0_GraphicsStructures_PHYLoader_PHYLoader.cpp

// Keep the standalone getter visible so VC8 can reuse the fallback slot between fields.
inline __declspec(noinline) void *Gff4::StructReader::ReadStringPtr(void *field, void *fallback)
{
    if (field)
    {
        unsigned int imageWords[2];
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*GetQword_0x0(imageWords));
        char *base = reinterpret_cast<char *>(header) + header->dataBase;
        return Gff4::ReadStringPtrAt(base, (dataPtr + static_cast<Gff4::Field *>(field)->offset) - base);
    }
    return *static_cast<void **>(fallback);
}

template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

}

static __forceinline const wchar_t *ReadNodeString(Gff4::StructReader *reader, unsigned int id, const wchar_t *fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return static_cast<const wchar_t *>(reader->ReadStringPtr(field, &fallback));
}

static __forceinline unsigned int ReadNodeDword(Gff4::StructReader *reader, unsigned int id, unsigned int fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, &fallback);
}

static __forceinline float ReadNodeFloat(Gff4::StructReader *reader, unsigned int id, float fallback)
{
    Gff4::TemplateView view;
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadFloat(field, &fallback);
}

static __forceinline void ReadNodeList(Gff4::StructReader *reader, Gff4::ListReader *list, unsigned int id)
{
    Gff4::TemplateView view;
    reader->ReadList(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static __forceinline void ReadNodeListPointer(Gff4::StructReader *reader, Gff4::StructReader::ListPointer *list,
                                              unsigned int id)
{
    Gff4::TemplateView view;
    reader->MakeListReader(list, reader->GetTemplateView(&view)->FindFieldById(id));
}

static __forceinline unsigned int ListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0;
}

static __forceinline unsigned int ListCountAt(const char *data, unsigned int offset)
{
    return data && offset != ~0u ? *reinterpret_cast<const unsigned int *>(data + offset) : 0;
}

static __forceinline Vector3 ReadNodeTranslation(Gff4::StructReader *reader, unsigned int id)
{
    Vector3 result;
    Math::Vector4f zero(0.0f, 0.0f, 0.0f);
    Gff4::TemplateView view;
    reader->ReadFloatVector3(&result, reader->GetTemplateView(&view)->FindFieldById(id), &zero.x);
    return result;
}

static __forceinline void AssignReadTranslation(Vector3 &out, const Vector3 &value)
{
    out.x = value.x;
    out.y = value.y;
    out.z = value.z;
}

// From
// src/Rendering/0x00589C90_GraphicsStructures_MorphNodeXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00589C90
void GraphicsStructures::MorphNodeXMLBuilder::ReadAttributes(void *attributeMap)
{
    morphName = (*static_cast<stdext::hash_map<std::wstring, ECBase::ECString> *>(
        attributeMap))[*(const std::wstring *)&g_morphNameAttribute];
}

static __forceinline void ReadPhyListEntry(Gff4::GenericRef &ref, const Gff4::ListPtr &list, const unsigned *entry)
{
    const unsigned offset = entry[1];
    _ReadBarrier();
    ref.block = list.block;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.typeIndex = static_cast<unsigned short>(entry[0]);
}

static __forceinline float ReadPhyFloatField(Gff4::StructReader *reader, unsigned int id, float initial)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadFloat(field, &initial);
}

static __forceinline unsigned int ReadPhyDwordField(Gff4::StructReader *reader, unsigned int id, unsigned int initial)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(field, &initial);
}

static __forceinline unsigned char ReadPhyByteField(Gff4::StructReader *reader, unsigned int id)
{
    unsigned char initial = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, &initial);
}

static __forceinline void ReadPhyCookedData(GraphicsStructures::PHYLoader *loader, Gff4::StructReader &shape,
                                            Physics::MemoryStream *stream)
{
    Gff4::StructReader::ListPointer list;
    shape.GetListReaderById(&list, 0x17bd);
    char *base = list.data;
    const int offset = list.offset;
    const unsigned count = (base != 0 && offset != -1) ? *reinterpret_cast<unsigned *>(base + offset) : 0;
    stream->storeBuffer(reinterpret_cast<int>(base + offset + 4), count);
    loader->part->SetShapeCookedData(stream);
}

// FUNCTION: 0x00589DB0
void GraphicsStructures::PHYLoader::ReadPHYShape(Gff4::StructReader *reader)
{
    part->BeginShape();
    const unsigned int type = ReadPhyDwordField(reader, 0x17aa, 0);
    ECBase::ECString name = reader->ReadWStringById(0x1861, ECBase::ECString());
    Math::Vector4f position;
    {
        Math::Vector4f fallback;
        fallback.x = 0.0f;
        fallback.y = 0.0f;
        fallback.z = 0.0f;
        fallback.w = 1.0f;
        reader->ReadFloatVector4(&position, reader->GetTemplateView().FindFieldById(0x17ad), &fallback.x);
    }
    Quaternion rotation;
    {
        Math::Vector4f defRot(0.0f, 0.0f, 0.0f, 1.0f);
        reader->ReadFloatVector4ById(&rotation, 0x17ac, &defRot);
    }
    ECBase::ECString materialName = reader->ReadWStringById(0x17ab, ECBase::ECString());
    const float volume = ReadPhyFloatField(reader, 0x1860, 0.0f);
    const unsigned int collisionGroup = ReadPhyDwordField(reader, 0x1865, 0x1f);
    const bool allowEmitterSpawn = ReadPhyByteField(reader, 0x1864) != 0;

    unsigned int mask = ReadPhyByteField(reader, 0x17af) ? 0xffffffff : 0;
    ReadPhyByteField(reader, 0x17b0);
    mask |= ReadPhyByteField(reader, 0x17b1) ? 0x1 : 0;
    mask |= ReadPhyByteField(reader, 0x17b2) ? 0x2 : 0;
    mask |= ReadPhyByteField(reader, 0x17b3) ? 0x4 : 0;
    mask |= ReadPhyByteField(reader, 0x17b4) ? 0x8 : 0;
    mask |= ReadPhyByteField(reader, 0x17b5) ? 0x20 : 0;
    mask |= ReadPhyByteField(reader, 0x17b6) ? 0x1000000 : 0;
    mask |= ReadPhyByteField(reader, 0x18a1) ? 0x2000000 : 0;
    mask |= ReadPhyByteField(reader, 0x1885) ? 0x100 : 0;
    mask |= ReadPhyByteField(reader, 0x1897) ? 0x10000 : 0;
    if (mask != 0)
    {
        mask |= 0x80000000;
    }
    const bool fadeable = ReadPhyByteField(reader, 0x186c) != 0;
    if (!fadeable && (mask & 0x20))
    {
        mask |= 0x2000;
    }

    part->SetShapeType(type);
    part->SetShapeName(const_cast<wchar_t *>(name.c_str()));
    part->SetShapePose(&position, &rotation);
    part->SetShapePhysicsMaterialName(const_cast<wchar_t *>(materialName.c_str()));
    part->SetShapeVolume(volume);
    part->SetShapeCollisionGroup(collisionGroup);
    part->SetShapeAllowEmitterSpawn(allowEmitterSpawn);
    part->SetShapeCollisionMask(mask);
    part->SetShapeFadeable(fadeable);

    Gff4::StructReader shape;
    {
        Gff4::GenericRef value;
        reader->GetValueRefById(&value, 0x1b56);
        Gff4::GenericRef ref;
        ref.block = value.block;
        ref.imageSize = value.imageSize;
        ref.typeIndex = static_cast<unsigned short>(value.typeIndex);
        ref.a = value.a;
        ref.GetStructReader(reinterpret_cast<unsigned int *>(&shape));
    }
    switch (type)
    {
    case 2: {
        float dimensions[3];
        const Math::Vector4f fallback(0.0f, 0.0f, 0.0f);
        shape.ReadFloatVector3ById(dimensions, 0x17b7, &fallback.x);
        part->SetShapeBoxDimensions(dimensions[0], dimensions[1], dimensions[2]);
        break;
    }
    case 3: {
        {
            float radius = 0.0f;
            part->SetShapeRadius(shape.ReadFloatById(0x17b8, &radius));
        }
        {
            float height = 0.0f;
            part->SetShapeHeight(shape.ReadFloatById(0x17b9, &height));
        }
        break;
    }
    case 1: {
        float radius = 0.0f;
        part->SetShapeRadius(shape.ReadFloatById(0x17b8, &radius));
        break;
    }
    case 5: {
        {
            unsigned int axis = 0;
            part->SetShapeMeshHeightFieldAxis(shape.ReadDwordById(0x17bb, &axis));
        }
        {
            float extent = 0.0f;
            part->SetShapeMeshHeightFieldExtent(shape.ReadFloatById(0x17bc, &extent));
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

#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <limits>

namespace
{
__forceinline unsigned int ReadUIntInl(Gff4::StructReader *r, unsigned int id, unsigned int def)
{
    Gff4::TemplateView view;
    void *f = r->GetTemplateView(&view)->FindFieldById(id);
    return r->ReadDword(f, &def);
}

__forceinline float ReadFloatInl(Gff4::StructReader *r, unsigned int id, const float &def)
{
    Gff4::TemplateView view;
    void *f = r->GetTemplateView(&view)->FindFieldById(id);
    return r->ReadFloat(f, const_cast<float *>(&def));
}

__forceinline unsigned int ReadUIntById(Gff4::StructReader &r, unsigned int id, unsigned int def)
{
    return r.ReadDwordById(id, &def);
}

__forceinline float ReadFltById(Gff4::StructReader &r, unsigned int id, float def)
{
    return r.ReadFloatById(id, &def);
}

} // namespace

namespace ReadPHYJoint
{
namespace ReadPHYJoint
{
float s_unlimited = std::numeric_limits<float>::infinity();

}

using ReadPHYJoint::s_unlimited;

} // namespace ReadPHYJoint

// FUNCTION: 0x0058A550
void GraphicsStructures::PHYLoader::ReadPHYJoint(Gff4::StructReader *reader)
{
    using ReadPHYJoint::s_unlimited;

    part->BeginJoint();

    ECBase::ECString targetName;
    Vector3f vec1;
    Vector3f vec2;
    Gff4::StructReader jointData;

    targetName = reader->ReadWStringById(0x17be, ECBase::ECString());

    unsigned int jointType = ReadUIntInl(reader, 0x17bf, 0);
    part->SetJointType(jointType);
    part->SetJointTarget(const_cast<wchar_t *>(targetName.c_str()));

    {
        Gff4::TemplateView view;
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp.x, reader->GetTemplateView(&view)->FindFieldById(0x17c1),
                                 &((Vector3 *)&Vector3f::UnitX())->x);
        *reinterpret_cast<__m128 *>(&vec1) = tmp.v;
    }
    {
        Gff4::TemplateView view;
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp.x, reader->GetTemplateView(&view)->FindFieldById(0x17c2),
                                 &((Vector3 *)&Vector3f::UnitX())->x);
        *reinterpret_cast<__m128 *>(&vec2) = tmp.v;
    }
    part->SetJointLocalNormals(&vec1, &vec2);

    {
        Gff4::TemplateView view;
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp.x, reader->GetTemplateView(&view)->FindFieldById(0x17c3),
                                 &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x);
        *reinterpret_cast<__m128 *>(&vec1) = tmp.v;
    }
    {
        Gff4::TemplateView view;
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp.x, reader->GetTemplateView(&view)->FindFieldById(0x17c4),
                                 &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x);
        *reinterpret_cast<__m128 *>(&vec2) = tmp.v;
    }
    part->SetJointLocalAnchors(&vec1, &vec2);

    {
        Gff4::TemplateView view;
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp.x, reader->GetTemplateView(&view)->FindFieldById(0x17c5), &Vector3f::UnitZ().x);
        *reinterpret_cast<__m128 *>(&vec1) = tmp.v;
    }
    {
        Gff4::TemplateView view;
        Math::Vector4f tmp;
        reader->ReadFloatVector3(&tmp.x, reader->GetTemplateView(&view)->FindFieldById(0x17c6), &Vector3f::UnitZ().x);
        *reinterpret_cast<__m128 *>(&vec2) = tmp.v;
    }
    part->SetJointLocalAxes(&vec1, &vec2);

    part->SetJointMaxForce(ReadFloatInl(reader, 0x17c7, s_unlimited));
    part->SetJointMaxTorque(ReadFloatInl(reader, 0x17c8, s_unlimited));
    {
        unsigned char collDef = 1;
        Gff4::TemplateView view;
        void *f = reader->GetTemplateView(&view)->FindFieldById(0x17c9);
        unsigned char collide = reader->ReadByte(f, &collDef);
        part->SetJointCollisionEnabled(collide != 0);
    }

    {
        Gff4::GenericRef tmpRef;
        reader->GetValueRefById(&tmpRef, 0x17c0);
        Gff4::GenericRef jointRef;
        jointRef.block = tmpRef.block;
        jointRef.imageSize = tmpRef.imageSize;
        jointRef.typeIndex = static_cast<unsigned short>(tmpRef.typeIndex);
        jointRef.a = tmpRef.a;
        jointRef.GetStructReader(reinterpret_cast<unsigned int *>(&jointData));
    }

    // Scratch values shared by the joint-type cases below (drive, motor and projection settings).
    unsigned int uval;
    float fltB;
    float fltC;
    float fltA;
    float motorOrAngle;
    float fltD;
    switch (jointType)
    {
    case 1: {
        Math::Vector4f limitA(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f limitB(0.0f, 0.0f, 0.0f, 1.0f);

        unsigned int x = ReadUIntById(jointData, 0x17eb, 2);
        unsigned int y = ReadUIntById(jointData, 0x17ec, 2);
        unsigned int z = ReadUIntById(jointData, 0x17ed, 2);
        part->SetD6LinearMotion(x, y, z);

        x = ReadUIntById(jointData, 0x17ee, 2);
        y = ReadUIntById(jointData, 0x17ef, 2);
        part->SetD6SwingMotion(x, y);

        {
            unsigned int def = 2;
            part->SetD6TwistMotionOrDistanceFlags(jointData.ReadDwordById(0x17f0, &def));
        }

        typedef Math::Vector4f (Gff4::StructReader::*ReadVec4ValFn)(unsigned int, float *);
        const ReadVec4ValFn readVec4 =
            reinterpret_cast<ReadVec4ValFn>(static_cast<void *(Gff4::StructReader::*)(void *, unsigned int, float *)>(
                &Gff4::StructReader::ReadFloatVector4ById));

        part->SetD6LinearLimit(
            (jointData.*readVec4)(0x17f1, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x)));

        limitA = (jointData.*readVec4)(0x17f2, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x));
        limitB = (jointData.*readVec4)(0x17f3, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x));
        part->SetD6SwingLimits(&limitA.x, &limitB.x);

        limitA = (jointData.*readVec4)(0x17f4, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x));
        limitB = (jointData.*readVec4)(0x17f5, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x));
        part->SetD6TwistLimits(&limitA.x, &limitB.x);

        Math::Vector4f defOrient(0.0f, 0.0f, 0.0f, 1.0f);
        typedef Quaternion (Gff4::StructReader::*ReadQuatValFn)(unsigned int, const Math::Vector4f &);
        part->SetD6DriveOrientation(
            (jointData.*
             reinterpret_cast<ReadQuatValFn>(static_cast<void *(Gff4::StructReader::*)(void *, unsigned int, void *)>(
                 &Gff4::StructReader::ReadFloatVector4ById)))(0x17f6, defOrient));

        uval = ReadUIntById(jointData, 0x17f7, 0);
        fltB = ReadFltById(jointData, 0x17f8, 0.0f);
        fltC = ReadFltById(jointData, 0x17f9, 0.0f);
        fltA = jointData.ReadFloatById(0x17fa, &s_unlimited);
        part->SetD6Drive(0, uval, fltB, fltC, fltA);
        uval = ReadUIntById(jointData, 0x17fb, 0);
        fltB = ReadFltById(jointData, 0x17fc, 0.0f);
        fltC = ReadFltById(jointData, 0x17fd, 0.0f);
        fltA = jointData.ReadFloatById(0x17fe, &s_unlimited);
        part->SetD6Drive(1, uval, fltB, fltC, fltA);
        uval = ReadUIntById(jointData, 0x17ff, 0);
        fltB = ReadFltById(jointData, 0x1800, 0.0f);
        fltC = ReadFltById(jointData, 0x1801, 0.0f);
        fltA = jointData.ReadFloatById(0x1802, &s_unlimited);
        part->SetD6Drive(2, uval, fltB, fltC, fltA);
        uval = ReadUIntById(jointData, 0x1803, 0);
        fltB = ReadFltById(jointData, 0x1804, 0.0f);
        fltC = ReadFltById(jointData, 0x1805, 0.0f);
        fltA = jointData.ReadFloatById(0x1806, &s_unlimited);
        part->SetD6Drive(3, uval, fltB, fltC, fltA);
        uval = ReadUIntById(jointData, 0x1807, 0);
        fltB = ReadFltById(jointData, 0x1808, 0.0f);
        fltC = ReadFltById(jointData, 0x1809, 0.0f);
        fltA = jointData.ReadFloatById(0x180a, &s_unlimited);
        part->SetD6Drive(4, uval, fltB, fltC, fltA);
        uval = ReadUIntById(jointData, 0x180b, 0);
        fltB = ReadFltById(jointData, 0x180c, 0.0f);
        fltC = ReadFltById(jointData, 0x180d, 0.0f);
        fltA = jointData.ReadFloatById(0x180e, &s_unlimited);
        part->SetD6Drive(5, uval, fltB, fltC, fltA);

        typedef Math::Vector4f (Gff4::StructReader::*ReadVec3ValFn)(int, const float *);
        const ReadVec3ValFn readVec3 = reinterpret_cast<ReadVec3ValFn>(&Gff4::StructReader::ReadFloatVector3ById);
        part->SetD6DrivePosition((jointData.*readVec3)(0x180f, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        part->SetD6DriveLinearVelocity(
            (jointData.*readVec3)(0x1810, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        part->SetD6DriveAngularVelocity(
            (jointData.*readVec3)(0x1811, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));

        fltB = ReadFltById(jointData, 0x1812, 0.10000000149011612f);
        fltC = ReadFltById(jointData, 0x1813, 0.08726640045642853f);
        float gearRatio = ReadFltById(jointData, 0x1814, 1.0f);
        unsigned int projMode = ReadUIntById(jointData, 0x1815, 0);
        part->SetD6Projection(projMode, fltB, fltC);
        part->SetD6GearRatio(gearRatio);
        {
            unsigned int def = 0;
            part->SetD6Flags(jointData.ReadDwordById(0x1816, &def));
        }
        break;
    }

    case 2: {
        float minDist = ReadFltById(jointData, 0x17de, 0.0f);
        float maxDist = ReadFltById(jointData, 0x17df, 0.0f);
        part->SetDistanceLimits(minDist, maxDist);
        {
            unsigned int def = 0;
            part->SetDistanceFlags(jointData.ReadDwordById(0x17e1, &def));
        }
        typedef Math::Vector4f (Gff4::StructReader::*ReadVec3ValFn)(int, const float *);
        part->SetDistanceSpring((jointData.*reinterpret_cast<ReadVec3ValFn>(&Gff4::StructReader::ReadFloatVector3ById))(
            0x17e0, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        break;
    }

    case 7: {
        typedef Math::Vector4f (Gff4::StructReader::*ReadVec3ValFn)(int, const float *);
        const ReadVec3ValFn readVec3 = reinterpret_cast<ReadVec3ValFn>(&Gff4::StructReader::ReadFloatVector3ById);
        Vector3f p1;
        Vector3f p2;
        *reinterpret_cast<__m128 *>(&p1) =
            (jointData.*readVec3)(0x17e2, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x).v;
        *reinterpret_cast<__m128 *>(&p2) =
            (jointData.*readVec3)(0x17e3, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x).v;
        part->SetPulleyPoints(reinterpret_cast<const __m128 *>(&p1), reinterpret_cast<const __m128 *>(&p2));
        {
            float def = 0.0f;
            part->SetPulleyDistance(jointData.ReadFloatById(0x17e4, &def));
        }
        {
            float def = 1.0f;
            part->SetPulleyStiffness(jointData.ReadFloatById(0x17e5, &def));
        }
        {
            float def = 1.0f;
            part->SetPulleyRatio(jointData.ReadFloatById(0x17e6, &def));
        }
        float velocity = jointData.ReadFloatById(0x17e7, &s_unlimited);
        fltD = ReadFltById(jointData, 0x17e8, 0.0f);
        unsigned char spinDef = 0;
        bool freeSpin = jointData.ReadByteById(0x17e9, &spinDef) != 0;
        part->SetPulleyMotor(velocity, fltD, freeSpin);
        {
            unsigned int def = 0;
            part->SetPulleyFlags(jointData.ReadDwordById(0x17ea, &def));
        }
        break;
    }

    case 8: {
        typedef Math::Vector4f (Gff4::StructReader::*ReadVec3ValFn)(int, const float *);
        const ReadVec3ValFn readVec3 = reinterpret_cast<ReadVec3ValFn>(&Gff4::StructReader::ReadFloatVector3ById);
        Vector3f lim1;
        Vector3f lim2;
        *reinterpret_cast<__m128 *>(&lim1) = (jointData.*readVec3)(0x17d4, &Vector3f::UnitZ().x).v;
        *reinterpret_cast<__m128 *>(&lim2) = (jointData.*readVec3)(0x17d5, &Vector3f::UnitZ().x).v;
        part->SetRevoluteLimits(&lim1.x, &lim2.x);
        fltA = ReadFltById(jointData, 0x17d6, 1.0f);
        motorOrAngle = ReadFltById(jointData, 0x17d7, 0.08726640045642853f);
        unsigned int projMode = ReadUIntById(jointData, 0x17d8, 0);
        part->SetRevoluteProjection(projMode, fltA, motorOrAngle);
        {
            unsigned int def = 0;
            part->SetRevoluteFlags(jointData.ReadDwordById(0x17dd, &def));
        }
        part->SetRevoluteSpring((jointData.*readVec3)(0x17d9, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        fltD = jointData.ReadFloatById(0x17da, &s_unlimited);
        motorOrAngle = ReadFltById(jointData, 0x17db, 0.0f);
        unsigned char spinDef = 0;
        bool freeSpin = jointData.ReadByteById(0x17dc, &spinDef) != 0;
        part->SetRevoluteMotor(fltD, motorOrAngle, freeSpin);
        break;
    }

    case 9: {
        typedef Math::Vector4f (Gff4::StructReader::*ReadVec3ValFn)(int, const float *);
        const ReadVec3ValFn readVec3 = reinterpret_cast<ReadVec3ValFn>(&Gff4::StructReader::ReadFloatVector3ById);
        Vector3f t1;
        Vector3f t2;
        part->SetSphericalSwingAxis((jointData.*readVec3)(0x17ca, &Vector3f::UnitZ().x));
        float projDist = ReadFltById(jointData, 0x17cb, 1.0f);
        *reinterpret_cast<__m128 *>(&t1) = (jointData.*readVec3)(0x17cc, &Vector3f::UnitZ().x).v;
        *reinterpret_cast<__m128 *>(&t2) = (jointData.*readVec3)(0x17cd, &Vector3f::UnitZ().x).v;
        part->SetSphericalTwistLimits(&t1.x, &t2.x);
        part->SetSphericalSwingLimit((jointData.*readVec3)(0x17ce, &Vector3f::UnitZ().x));
        part->SetSphericalTwistSpring(
            (jointData.*readVec3)(0x17cf, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        part->SetSphericalSwingSpring(
            (jointData.*readVec3)(0x17d0, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        part->SetSphericalJointSpring(
            (jointData.*readVec3)(0x17d1, &reinterpret_cast<const Vector3 &>(Vector3f::Zero()).x));
        {
            unsigned int def = 0;
            part->SetSphericalProjectionMode(projDist, jointData.ReadDwordById(0x17d2, &def));
        }
        {
            unsigned int def = 0;
            part->SetSphericalFlags(jointData.ReadDwordById(0x17d3, &def));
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

// FUNCTION: 0x0058B7E0
void GraphicsStructures::PHYLoader::ReadPHYCollisionObject(Gff4::StructReader *reader)
{
    const float density = ReadPhyFloatField(reader, 0x17a8, 10.0f);
    const float volume = ReadPhyFloatField(reader, 0x185c, 0.0f);
    const unsigned int objectType = ReadPhyDwordField(reader, 0x17a9, 0);
    const unsigned int collisionGroup = ReadPhyDwordField(reader, 0x1865, 0);

    part->BeginCollisionObject();
    part->SetCollisionObjectDensity(density);
    part->SetCollisionObjectVolume(volume);
    part->SetCollisionObjectType(objectType);
    part->SetCollisionObjectCollisionGroup(collisionGroup);

    Gff4::ListPtr listRef;
    {
        Gff4::ListPtr output;
        reader->GetListPtrById(&output, 0x1b57);
        listRef = output;
    }
    const unsigned *list = listRef.list;
    const unsigned count = list ? *list : 0;
    _WriteBarrier();
    if (count > 0)
    {
        const unsigned *entry = list + 1;
        unsigned remaining = count;
        const Gff4::ListPtr listView = listRef;
        do
        {
            Gff4::GenericRef genericRef;
            ReadPhyListEntry(genericRef, listView, entry);
            Gff4::StructReader child;
            genericRef.GetStructReader(reinterpret_cast<unsigned int *>(&child));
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
            entry += 2;
            --remaining;
        } while (remaining != 0);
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

static __forceinline unsigned ReadPhyNodeCount(const unsigned *p)
{
    _ReadWriteBarrier();
    return *p;
}

// FUNCTION: 0x0058BA10
void GraphicsStructures::PHYLoader::ReadPHYNode(Gff4::StructReader *reader)
{
    ECBase::ECString nodeName = reader->ReadWStringById(6000, ECBase::ECString());
    part->BeginNode(nodeName);

    union {
        Gff4::ListPtr listRef;
        Gff4::GenericRef genericRef;
    } ref;
    reader->GetListPtrById(&ref.listRef, 6999);
    const unsigned *list = static_cast<const volatile Gff4::ListPtr &>(ref.listRef).list;
    unsigned count = list ? *list : 0;
    _WriteBarrier();
    if (count > 0)
    {
        const unsigned imageSize = ref.listRef.imageSize;
        Block *block = ref.listRef.block;
        const unsigned *offsetWord = list + 2;
        unsigned remaining = count;
        for (unsigned i = 0; i < ReadPhyNodeCount(&remaining); ++i)
        {
            ref.genericRef = Gff4::MakeRef(block, imageSize, *offsetWord, offsetWord[-1]);
            Gff4::StructReader child;
            ref.genericRef.GetStructReader(reinterpret_cast<unsigned int *>(&child));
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
    RootName rootName(*reader);
    ECBase::ECString &name = rootName.Get();
    const unsigned extensionLength = g_mmhExtension.size();
    if (name.EndsWithNoCase(g_mmhExtension, extensionLength))
    {
        name.resize(name.size() - extensionLength);
    }
    part->BeginRoot(const_cast<wchar_t *>(name.c_str()));

    union {
        float volume;
        unsigned remaining;
    } state;
    {
        state.volume = 0.0f;
        Gff4::TemplateView view;
        void *field = reader->GetTemplateView(&view)->FindFieldById(0x185d);
        state.volume = reader->ReadFloat(field, &state.volume);
        part->SetObjectVolume(state.volume);
    }

    union {
        Gff4::ListPtr listRef;
        Gff4::GenericRef genericRef;
    } ref;
    reader->GetListPtrById(&ref.listRef, 6999);
    const unsigned *list = ref.listRef.list;
    const unsigned count = ref.listRef.Count();
    _WriteBarrier();
    if (count > 0)
    {
        const unsigned imageSize = ref.listRef.imageSize;
        Block *block = ref.listRef.block;
        const unsigned *offsetWord = list + 2;
        state.remaining = count;
        do
        {
            ref.genericRef = Gff4::MakeRef(block, imageSize, *offsetWord, offsetWord[-1]);
            Gff4::StructReader child;
            ref.genericRef.GetStructReader(reinterpret_cast<unsigned int *>(&child));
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

// From src/Physics/0x0058BD60_GraphicsStructures_PHYLoader_PHYLoader.cpp
// FUNCTION: 0x0058BD60
GraphicsStructures::PHYLoader::PHYLoader(Multithreading::SynchSafePointer<int> safePointer) : part(0), sync(safePointer)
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
        p->SetBlueprint(*reinterpret_cast<Multithreading::SynchSafePointer<ObjectBlueprint> *>(&sync));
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

// From src/Physics/0x0058BF00_GraphicsStructures_PHYLoader_LoadFromResource.cpp
// FUNCTION: 0x0058BF00
bool PHYLoader::LoadFromResource(const void *name, int unused)
{
    Resources res = Resources::Find(*(const ECBase::ECString *)name, DAT_00AF046C);
    if (res.resource != 0)
    {
        return LoadPHY(res.Data(), res.Size(), unused);
    }
    return false;
}
