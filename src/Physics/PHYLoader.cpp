#include "GraphicsStructures/PHYLoader.h"
#include "GraphicsStructures/PHYBuilder.h"
#include "GraphicsStructures/PHYToBlueprintBuilder.h"
#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ImageView.h"
#include "Resources.h" // verified class header (tools/adopt.py)
#include "dao_vc8_intrin.h"

#pragma intrinsic(_WriteBarrier)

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
struct ListPtr
{
    const unsigned *list;
    Block *block;
    unsigned imageSize;

    __forceinline unsigned Count() const
    {
        return list ? *list : 0;
    }
};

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
