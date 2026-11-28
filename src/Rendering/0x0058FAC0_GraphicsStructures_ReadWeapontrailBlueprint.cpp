#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include "ArrivalPoint.h"      // Complete string operations and the same 0x1c-byte layout.
#pragma intrinsic(_ReadBarrier)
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
// On x86 these aggregate returns use the explicit output slot exposed by
// StructReader.h. Keep the returned temporaries' original C++ lifetimes.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringReturn)(unsigned, const ECBase::ECString &);
#define ReadString(reader, id, def)                                                                                    \
    ((reader)->*reinterpret_cast<ReadStringReturn>(&Gff4::StructReader::ReadWStringById))(id, def)
__declspec(noalias) __forceinline void ReadList(Gff4::StructReader *reader, void *out, unsigned id)
{
    reader->GetListPtrById(out, id);
}
class GraphicsStructures
{
  public:
    struct ObjectNodeWeapontrailBlueprint
    {
        char pad[0xc0];
        ECBase::ECString name;
        char padDC[0x1c];
        std::vector<void *> children;
        char pad108[0x28];
        float unk130, unk134;
        char pad138[0x1c];
        ECBase::ECString name2;
        bool unk170;
        char pad171[0xf];
        ObjectNodeWeapontrailBlueprint();
    };
    char pad0[0x10];
    std::vector<unsigned> stack;
    void *ReadEmitterGroupBlueprint(Gff4::StructReader *);
    void *ReadBoneBlueprint(Gff4::StructReader *);
    void *ReadEmitterTargetBlueprint(Gff4::StructReader *);
    void *ReadMeshBlueprint(Gff4::StructReader *);
    void *ReadTerrainBlueprint(Gff4::StructReader *);
    ObjectNodeWeapontrailBlueprint *ReadWeapontrailBlueprint(Gff4::StructReader *);
    void *ReadSnaptoPointBlueprint(Gff4::StructReader *);
    void *ReadLightProbeBlueprint(Gff4::StructReader *);
    void *ReadUsePointBlueprint(Gff4::StructReader *);
    void *ReadAmbientLightBlueprint(Gff4::StructReader *);
    void *ReadClothBlueprint(Gff4::StructReader *);
    void *ReadPointLightBlueprint(Gff4::StructReader *);
    void *ReadCrustBlueprint(Gff4::StructReader *);
    void *ReadEmitterBlueprint(Gff4::StructReader *);
    bool ReadLightProbeEnvMapNode(Gff4::StructReader *, ObjectNodeWeapontrailBlueprint *);
    bool ReadLightProbeIrradianceNode(Gff4::StructReader *, ObjectNodeWeapontrailBlueprint *);
    bool ReadNodeRotation(void *, void *);
    bool ReadNodeTranslation(void *, void *);
    bool ReadExport(void *, void *);
};
struct List
{
    unsigned *data;
    int a, b;
};
// FUNCTION: 0x0058FAC0
GraphicsStructures::ObjectNodeWeapontrailBlueprint *GraphicsStructures::ReadWeapontrailBlueprint(
    Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 28;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeWeapontrailBlueprint *node = new ObjectNodeWeapontrailBlueprint;
    if (!node)
        return 0;
    node->name = ReadString(reader, 6000, ECBase::ECString());
    node->name2 = ReadString(reader, 6001, ECBase::ECString());
    {
        float def = 0;
        void *f = reader->GetTemplateView().FindFieldById(0x1894);
        node->unk130 = reader->ReadFloat(f, &def);
    }
    {
        float def = 0;
        void *f = reader->GetTemplateView().FindFieldById(0x1895);
        node->unk134 = reader->ReadFloat(f, &def);
    }
    {
        unsigned char b = 0;
        void *f = reader->GetTemplateView().FindFieldById(0x18c4);
        node->unk170 = reader->ReadByte(f, &b) != 0;
    }
    void *child = 0;
    List list;
    {
        List output;
        reader->GetListPtrById(&output, 6999);
        list = output;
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
        case 0x6c737274:
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477:
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x6e72746e:
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x70616e73:
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x70727375:
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x72706c6e:
            child = ReadLightProbeBlueprint(&sub);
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
