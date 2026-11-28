#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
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
struct Entry
{
    unsigned short type;
    unsigned short pad;
    int offset;
};
namespace Gff4
{

struct StructReader
{
    int pad[4];
    ECBase::ECString ReadWStringById(unsigned, const ECBase::ECString &);
    __declspec(noalias) void GetListPtrById(void *, unsigned);
    TemplateView GetTemplateView();
};
struct GenericRef
{
    int a, b, c, d;
    __forceinline GenericRef(const int &x, const int &y, const Entry *entry)
    {
        c = entry->offset;
        a = x;
        b = y;
        d = entry->type;
    }
    void GetStructReader(StructReader *);
};
} // namespace Gff4
class GraphicsStructures
{
  public:
    struct ObjectNodeTerrainBlueprint
    {
        char pad[0xc0];
        ECBase::ECString name;
        char padDC[0x1c];
        std::vector<void *> children;
        char pad108[0x28];
        ECBase::ECString name2, name3, name4;
        char pad184[0xc];
        ObjectNodeTerrainBlueprint();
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
struct List
{
    unsigned *data;
    int a, b;
};
// FUNCTION: 0x005927B0
void *GraphicsStructures::ReadTerrainBlueprint(Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 12;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeTerrainBlueprint *node = new ObjectNodeTerrainBlueprint;
    if (!node)
        return 0;
    node->name = reader->ReadWStringById(6000, ECBase::ECString());
    node->name2 = reader->ReadWStringById(6004, ECBase::ECString());
    node->name3 = reader->ReadWStringById(6001, ECBase::ECString());
    node->name4 = reader->ReadWStringById(6002, ECBase::ECString());
    void *child = 0;
    List list;
    reader->GetListPtrById(&list, 6999);
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *entry = (Entry *)(list.data + 1) + i;
        Gff4::StructReader sub;
        Gff4::GenericRef(list.a, list.b, entry).GetStructReader(&sub);
        unsigned label = sub.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461:
            goto checkChild;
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
    checkChild:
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
