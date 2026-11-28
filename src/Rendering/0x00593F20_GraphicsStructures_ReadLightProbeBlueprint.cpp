#include <new>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
    wstring &operator=(const wstring &);
};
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
// Model the return temporaries whose storage is explicit in StructReader.h.
struct StringTemporary
{
    int data[7];
    __forceinline StringTemporary(Gff4::StructReader *reader, const std::wstring &fallback, std::wstring *&result)
    {
        result = (std::wstring *)reader->ReadWStringById(data, 6000, (void *)&fallback);
    }
    __forceinline ~StringTemporary()
    {
        ((std::wstring *)data)->~wstring();
    }
};
struct ViewTemporary
{
    Gff4::TemplateView view;
    __forceinline ViewTemporary()
    {
    }
};
__forceinline Gff4::TemplateView &ReadView(Gff4::StructReader *reader, const ViewTemporary &out = ViewTemporary())
{
    return *(Gff4::TemplateView *)reader->GetTemplateView((void *)&out);
}
class GraphicsStructures
{
  public:
    struct ObjectNodeLightProbeBlueprint
    {
        char pad[0xc0];
        std::wstring name;
        char padDC[0x1c];
        std::vector<void *> children;
        char pad108[0x118];
        ObjectNodeLightProbeBlueprint();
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
    ObjectNodeLightProbeBlueprint *ReadLightProbeBlueprint(Gff4::StructReader *);
    void *ReadUsePointBlueprint(Gff4::StructReader *);
    void *ReadAmbientLightBlueprint(Gff4::StructReader *);
    void *ReadClothBlueprint(Gff4::StructReader *);
    void *ReadPointLightBlueprint(Gff4::StructReader *);
    void *ReadCrustBlueprint(Gff4::StructReader *);
    void *ReadEmitterBlueprint(Gff4::StructReader *);
    bool ReadLightProbeEnvMapNode(Gff4::StructReader *, ObjectNodeLightProbeBlueprint *);
    bool ReadLightProbeIrradianceNode(Gff4::StructReader *, ObjectNodeLightProbeBlueprint *);
    bool ReadNodeRotation(void *, void *);
    bool ReadNodeTranslation(void *, void *);
    bool ReadExport(void *, void *);
};
struct List
{
    unsigned *data;
    int a, b;
};
// FUNCTION: 0x00593F20
GraphicsStructures::ObjectNodeLightProbeBlueprint *GraphicsStructures::ReadLightProbeBlueprint(
    Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 5;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeLightProbeBlueprint *node = new ObjectNodeLightProbeBlueprint;
    if (!node)
        return 0;
    std::wstring *nameResult;
    node->name = (StringTemporary(reader, std::wstring(), nameResult), *nameResult);
    void *child = 0;
    List list;
    reader->GetListPtrById(&list, 6999);
    unsigned *data = list.data;
    unsigned count = data ? *data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *entry = (Entry *)(data + 1) + i;
        Gff4::StructReader sub;
        Gff4::GenericRef(list.a, list.b, entry).GetStructReader(&sub);
        unsigned label = ReadView(&sub).GetLabel();
        switch (label)
        {
        case 0x6c66726e:
            ReadLightProbeEnvMapNode(&sub, node);
            break;
        case 0x7272696e:
            ReadLightProbeIrradianceNode(&sub, node);
            break;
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
