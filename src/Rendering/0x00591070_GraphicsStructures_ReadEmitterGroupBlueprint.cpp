#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
// Isolate auxiliary declarations that conflict with the existing view and
// string.
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadBarrier)
#include "ECBase/ECString.h"
namespace std
{

template <class T> struct vector
{
    void *alloc;
    T *first;
    T *last;
    T *end;
    __declspec(noalias) void push_back(const T &);
    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
};
} // namespace std
namespace Gff4
{

struct GenericRef
{
    int a, b, c, d;
    __forceinline GenericRef(int x, int y, int z, int w)
    {
        c = z;
        a = x;
        b = y;
        d = w;
    }
    void GetStructReader(StructReader *);
};
} // namespace Gff4
class GraphicsStructures
{
  public:
    struct ObjectNodeEmitterGroupBlueprint
    {
        char pad[0xc0];
        ECBase::ECString name;
        char padDC[0x1c];
        std::vector<void *> children;
        char pad108[0x28];
        ECBase::ECString name2;
        char pad14c[4];
        ObjectNodeEmitterGroupBlueprint();
    };
    char pad0[0x10];
    std::vector<unsigned> stack;
    void *ReadEmitterGroupBlueprint(Gff4::StructReader *);
    void *ReadBoneBlueprint(Gff4::StructReader *);
    void *ReadEmitterTargetBlueprint(Gff4::StructReader *);
    void *ReadMeshBlueprint(Gff4::StructReader *);
    void *ReadTerrainBlueprint(Gff4::StructReader *);
    void *ReadWeapontrailBlueprint(Gff4::StructReader *);
    void *ReadSnaptoPointBlueprint(Gff4::StructReader *);
    void *ReadLightProbeBlueprint(Gff4::StructReader *);
    void *ReadUsePointBlueprint(Gff4::StructReader *);
    void *ReadAmbientLightBlueprint(Gff4::StructReader *);
    void *ReadClothBlueprint(Gff4::StructReader *);
    void *ReadPointLightBlueprint(Gff4::StructReader *);
    void *ReadCrustBlueprint(Gff4::StructReader *);
    void *ReadEmitterBlueprint(Gff4::StructReader *);
    bool ReadNodeRotation(void *, void *);
    bool ReadNodeTranslation(void *, void *);
    bool ReadExport(void *, void *);
};
// These value-returning call types express the same x86 hidden-output ABI,
// while letting the compiler manage the original temporary lifetimes.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned, const ECBase::ECString &);
struct Entry
{
    unsigned short type;
    unsigned short pad;
    int offset;
};
struct List
{
    unsigned *data;
    int a, b;
};
// FUNCTION: 0x00591070
void *GraphicsStructures::ReadEmitterGroupBlueprint(Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 29;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeEmitterGroupBlueprint *node = new ObjectNodeEmitterGroupBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    node->name2 =
        (reader->*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(6001, ECBase::ECString());
    void *child = 0;
    List list;
    {
        List temporary;
        reader->GetListPtrById(&temporary, 6999);
        list = temporary;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *entry = (Entry *)(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        Gff4::GenericRef(list.a, list.b, dataOffset, entry->type).GetStructReader(&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x65646f6e:
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72:
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e:
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65:
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d:
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x746c616e:
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e:
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e:
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263:
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078:
            ReadExport(&sub, node);
            break;
        case 0x746d656e:
            child = ReadEmitterBlueprint(&sub);
            break;
        }
        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->size() > 0)
        --path->last;
    return node;
}
