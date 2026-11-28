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
