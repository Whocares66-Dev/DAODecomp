#include "GraphicsStructures/PHYLoader.h"
#include "GraphicsStructures/PHYBuilder.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include "Gff4/ImageView.h"
#include "Resources.h" // verified class header (tools/adopt.py)
#include "dao_vc8_intrin.h"
#include "Gff4/ListReader.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include "Physics/MemoryStream.h"
#include "Math/Float4.h"

#pragma intrinsic(_WriteBarrier, _ReadBarrier, _ReadWriteBarrier)

template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::resize(size_type);

extern ECBase::ECString g_mmhExtension;
extern int DAT_00af046c;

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
    ref.unkC = type & 0xffff;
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
        reader.ReadWStringById(storage, 6000, const_cast<ECBase::ECString *>(&fallback));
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
    Resources res = Resources::Find(const_cast<void *>(name), DAT_00af046c);
    if (res.resource != 0)
    {
        return LoadPHY(res.Data(), res.Size(), unused);
    }
    return false;
}

static __forceinline void ReadPhyListEntry(Gff4::GenericRef &ref, const Gff4::ListPtr &list, const unsigned *entry)
{
    const unsigned offset = entry[1];
    _ReadBarrier();
    ref.block = list.block;
    ref.imageSize = list.imageSize;
    ref.a = offset;
    ref.unkC = static_cast<unsigned short>(entry[0]);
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
    Quaternion rotation = reader->ReadFloatVector4ById(0x17ac, Math::Vector4f(0.0f, 0.0f, 0.0f, 1.0f));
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
        ref.unkC = static_cast<unsigned short>(value.unkC);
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
