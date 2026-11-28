#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
// Isolate the reader header's auxiliary declarations from this caller's types.
// Retain the caller's noalias contract on the verified declaration.
#define GetListPtrById(...)                                                                                            \
    UnannotatedGetListPtrById(__VA_ARGS__);                                                                            \
    __declspec(noalias) void *GetListPtrById(__VA_ARGS__)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#undef GetListPtrById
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
        a = x;
        b = y;
        c = z;
        d = w;
    }
    void GetStructReader(StructReader *);
};
} // namespace Gff4
// The reader's explicit output parameter is the ABI's hidden return buffer.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringResult)(unsigned, const ECBase::ECString &);
class ObjectNode;
namespace Multithreading
{
template <class T> struct SynchSafePointer
{
    T *target;
    unsigned char weak;
    void CopyFrom(const SynchSafePointer &);
    __forceinline SynchSafePointer(const SynchSafePointer &other)
    {
        CopyFrom(other);
    }
};
} // namespace Multithreading
class GraphicsStructures
{
  public:
    struct ObjectNodeBlueprint
    {
        virtual ~ObjectNodeBlueprint();
        char pad[0xbc];
        ECBase::ECString name;
        char padDC[0x1c];
        std::vector<ObjectNodeBlueprint *> children;
        char pad108[0x28];
        ObjectNodeBlueprint();
    };
    struct ObjectNodeEmitterTargetBlueprint : ObjectNodeBlueprint
    {
        ObjectNodeEmitterTargetBlueprint()
        {
        }
    };
    char pad0[0x10];
    std::vector<unsigned> stack;
    char pad20[4];
    Multithreading::SynchSafePointer<ObjectNode> nodePtr;
    ObjectNodeBlueprint *ReadEmitterGroupBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadBoneBlueprint(Gff4::StructReader *);
    ObjectNodeEmitterTargetBlueprint *ReadEmitterTargetBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadMeshBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadTerrainBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadWeapontrailBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadSnaptoPointBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadLightProbeBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadUsePointBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadAmbientLightBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadClothBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadPointLightBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadCrustBlueprint(Gff4::StructReader *);
    ObjectNodeBlueprint *ReadEmitterBlueprint(Gff4::StructReader *);
    bool ReadNodeRotation(Gff4::StructReader *, ObjectNodeBlueprint *);
    bool ReadNodeTranslation(Gff4::StructReader *, ObjectNodeBlueprint *);
    bool ReadExport(Gff4::StructReader *, ObjectNodeBlueprint *);
    bool ReadNodeBoundingBox(Gff4::StructReader *, Multithreading::SynchSafePointer<ObjectNode>);
};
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
// FUNCTION: 0x00595A90
GraphicsStructures::ObjectNodeEmitterTargetBlueprint *GraphicsStructures::ReadEmitterTargetBlueprint(
    Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 26;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeEmitterTargetBlueprint *node = new ObjectNodeEmitterTargetBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<ReadStringResult>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    ObjectNodeBlueprint *child = 0;
    List list;
    reader->GetListPtrById(&list, 6999);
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
        case 0x786f6262:
            ReadNodeBoundingBox(&sub, nodePtr);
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
