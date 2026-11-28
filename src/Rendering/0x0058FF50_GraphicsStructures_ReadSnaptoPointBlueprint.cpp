#include "ECBase/ECString.h"
#include <string>
namespace std
{
template <> wstring &wstring::operator=(const wstring &);
}
#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h"
#include "Graphics/IMemoryFootprint.h"
// Isolate auxiliary declarations that differ from the existing caller types.
#include <xmmintrin.h>
// Supply operations omitted from the header's minimal string declaration.
// Retain the caller's no-alias contract without changing the verified
// signature.
#define GetListPtrById(...)                                                                                            \
    UnusedListDeclaration(__VA_ARGS__);                                                                                \
    __declspec(noalias) void *GetListPtrById(__VA_ARGS__)
#include "Gff4/StructReader.h"
#undef GetListPtrById

#pragma intrinsic(_ReadBarrier)

namespace std
{
template <class T> struct vector
{
    void *allocator;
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
struct ListEntry
{
    unsigned short type;
    unsigned short unk2;
    int offset;
};

struct ListRef
{
    unsigned *data;
    int unk4, unk8;
};

struct GenericRef
{
    int unk0, unk4, offset, type;
    __forceinline GenericRef(int a, int b, int dataOffset, int fieldType)
        : unk0(a), unk4(b), offset(dataOffset), type(fieldType)
    {
    }
    void GetStructReader(StructReader *out);
};
} // namespace Gff4

__forceinline void ReadList(Gff4::StructReader *reader, Gff4::ListRef *list, unsigned id)
{
    reader->GetListPtrById(list, id);
}

__forceinline unsigned ReadTemplateLabel(Gff4::StructReader *reader)
{
    Gff4::TemplateView view;
    return ((Gff4::TemplateView *)reader->GetTemplateView(&view))->GetLabel();
}

// The verified explicit output signature has the same ABI as an aggregate
// return.
typedef ECBase::ECString (__thiscall Gff4::StructReader::*ReadWideMethod)(unsigned, const ECBase::ECString &);

class GraphicsStructures
{
  public:
    class ObjectNode;
    struct ObjectNodeBlueprint : Graphics::IMemoryFootprint
    {
        ObjectNodeBlueprint();
        virtual ~ObjectNodeBlueprint();
        virtual void GetMemoryFootprint(int *, int *);
        virtual ObjectNode *Instantiate(char **, void *, void *, void *, int, int *) = 0;
        virtual unsigned GetNodeSize() = 0;
        char pad4[0xbc];
        ECBase::ECString name;
        ECBase::ECString name2;
        std::vector<ObjectNodeBlueprint *> children;
        char pad108[0x28];
    };

    struct ObjectNodeSnaptoPointBlueprint : ObjectNodeBlueprint
    {
        ObjectNodeSnaptoPointBlueprint()
        {
        }
        virtual ~ObjectNodeSnaptoPointBlueprint();
        virtual void GetMemoryFootprint(int *, int *);
        virtual ObjectNode *Instantiate(char **, void *, void *, void *, int, int *);
        virtual unsigned GetNodeSize();
    };

    char pad0[0x10];
    std::vector<unsigned> stack;

    ObjectNodeBlueprint *ReadBoneBlueprint(Gff4::StructReader *);
    bool ReadNodeRotation(Gff4::StructReader *, ObjectNodeBlueprint *);
    ObjectNodeBlueprint *ReadEmitterGroupBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadEmitterTargetBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadMeshBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadTerrainBlueprint(Gff4::StructReader *);
    bool ReadNodeTranslation(Gff4::StructReader *, ObjectNodeBlueprint *);
    ObjectNodeBlueprint *ReadWeapontrailBlueprint(Gff4::StructReader *);
    ObjectNodeSnaptoPointBlueprint *ReadSnaptoPointBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadLightProbeBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadUsePointBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadAmbientLightBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadClothBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadPointLightBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadCrustBlueprint(Gff4::StructReader *);
    bool ReadExport(Gff4::StructReader *, ObjectNodeBlueprint *);
    ObjectNodeBlueprint *ReadEmitterBlueprint(Gff4::StructReader *);
};

// FUNCTION: 0x0058FF50
GraphicsStructures::ObjectNodeSnaptoPointBlueprint *GraphicsStructures::ReadSnaptoPointBlueprint(
    Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 25;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeSnaptoPointBlueprint *node = new ObjectNodeSnaptoPointBlueprint;
    if (!node)
        return 0;

    node->name =
        (reader->*reinterpret_cast<ReadWideMethod>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    Gff4::ListRef list;
    ReadList(reader, &list, 6999);
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Gff4::ListEntry *entry = reinterpret_cast<Gff4::ListEntry *>(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        Gff4::GenericRef(list.unk4, list.unk8, dataOffset, entry->type).GetStructReader(&sub);

        unsigned label = ReadTemplateLabel(&sub);
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x65646f6e: // node
            child = ReadBoneBlueprint(&sub);
            break;
        case 0x61746f72: // rota
            ReadNodeRotation(&sub, node);
            break;
        case 0x676d656e: // nemg
            child = ReadEmitterGroupBlueprint(&sub);
            break;
        case 0x67746d65: // emtg
            child = ReadEmitterTargetBlueprint(&sub);
            break;
        case 0x6868736d: // mshh
            child = ReadMeshBlueprint(&sub);
            break;
        case 0x6e72746e: // ntrn
            child = ReadTerrainBlueprint(&sub);
            break;
        case 0x6c737274: // trsl
            ReadNodeTranslation(&sub, node);
            break;
        case 0x6c727477: // wtrl
            child = ReadWeapontrailBlueprint(&sub);
            break;
        case 0x70616e73: // snap
            child = ReadSnaptoPointBlueprint(&sub);
            break;
        case 0x72706c6e: // nlpr
            child = ReadLightProbeBlueprint(&sub);
            break;
        case 0x70727375: // usrp
            child = ReadUsePointBlueprint(&sub);
            break;
        case 0x746c616e: // nalt
            child = ReadAmbientLightBlueprint(&sub);
            break;
        case 0x746c636e: // nclt
            child = ReadClothBlueprint(&sub);
            break;
        case 0x746c706e: // nplt
            child = ReadPointLightBlueprint(&sub);
            break;
        case 0x74737263: // crst
            child = ReadCrustBlueprint(&sub);
            break;
        case 0x74727078: // xprt
            ReadExport(&sub, node);
            break;
        case 0x746d656e: // nemt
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
