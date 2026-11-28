#include <new>
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
// Isolate auxiliary stand-ins that conflict with the separately verified types.
// Preserve the original call purity attribute on the header declaration.
#define GetListPtrById(out, id)                                                                                        \
    UnusedListDeclaration(out, id);                                                                                    \
    __declspec(noalias) void *GetListPtrById(out, id)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#undef GetListPtrById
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
struct ObjectNodeVector
{
    float x, y, z, w;
};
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
// These value-return signatures describe the hidden output-buffer ABI.
typedef ECBase::ECString (Gff4::StructReader::*WStringValueReader)(unsigned, const ECBase::ECString &);
typedef ObjectNodeVector (Gff4::StructReader::*VectorValueReader)(unsigned, const ObjectNodeVector &);

class GraphicsStructures
{
  public:
    struct ObjectNodePointLightBlueprint
    {
        char pad[0xc0];
        ECBase::ECString name;
        char padDC[0x1c];
        std::vector<void *> children;
        char pad108[0x28];
        ObjectNodeVector color;
        float unk140;
        float unk144;
        float unk148, unk14c, unk150;
        unsigned unk154;
        int unk158;
        bool unk15c;
        unsigned char unk15d;
        bool unk15e, unk15f;
        ObjectNodePointLightBlueprint();
    };
    char pad0[0x10];
    std::vector<unsigned> stack;
    void *ReadLightProbeBlueprint(Gff4::StructReader *);
    void *ReadEmitterGroupBlueprint(Gff4::StructReader *);
    void *ReadBoneBlueprint(Gff4::StructReader *);
    void *ReadEmitterTargetBlueprint(Gff4::StructReader *);
    void *ReadMeshBlueprint(Gff4::StructReader *);
    void *ReadTerrainBlueprint(Gff4::StructReader *);
    void *ReadWeapontrailBlueprint(Gff4::StructReader *);
    void *ReadSnaptoPointBlueprint(Gff4::StructReader *);
    ObjectNodePointLightBlueprint *ReadPointLightBlueprint(Gff4::StructReader *);
    void *ReadUsePointBlueprint(Gff4::StructReader *);
    void *ReadAmbientLightBlueprint(Gff4::StructReader *);
    void *ReadClothBlueprint(Gff4::StructReader *);
    void *ReadCrustBlueprint(Gff4::StructReader *);
    void *ReadEmitterBlueprint(Gff4::StructReader *);
    bool ReadLightProbeEnvMapNode(Gff4::StructReader *, ObjectNodePointLightBlueprint *);
    bool ReadLightProbeIrradianceNode(Gff4::StructReader *, ObjectNodePointLightBlueprint *);
    bool ReadNodeRotation(void *, void *);
    bool ReadNodeTranslation(void *, void *);
    bool ReadExport(void *, void *);
};
struct List
{
    unsigned *data;
    int a, b;
};
// FUNCTION: 0x005946F0
GraphicsStructures::ObjectNodePointLightBlueprint *GraphicsStructures::ReadPointLightBlueprint(
    Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 3;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodePointLightBlueprint *node = new ObjectNodePointLightBlueprint;
    if (!node)
        return 0;
    node->name =
        (reader->*reinterpret_cast<WStringValueReader>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    {
        ObjectNodeVector zero = {0.0, 0.0, 0.0, 0.0};
        node->color =
            (reader->*reinterpret_cast<VectorValueReader>(&Gff4::StructReader::ReadVector4ById))(0x1777, zero);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x1778);
        node->unk140 = reader->ReadFloat(field, &def);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x1869);
        node->unk148 = reader->ReadFloat(field, &def);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x186a);
        node->unk14c = reader->ReadFloat(field, &def);
    }
    {
        float def = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x186b);
        node->unk150 = reader->ReadFloat(field, &def);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1779);
        node->unk15c = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x18c4);
        node->unk15f = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned d = -2;
        void *field = reader->GetTemplateView().FindFieldById(0x1774);
        node->unk154 = reader->ReadDword((unsigned *)field, &d);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x18c3);
        node->unk15e = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x18c9);
        node->unk15d = reader->ReadByte(field, &b);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1898);
        switch (reader->ReadByte(field, &b))
        {
        case 0:
            node->unk158 = 0;
            break;
        case 1:
            node->unk158 = 1;
            break;
        case 2:
            node->unk158 = 2;
            break;
        default:
            node->unk158 = 0;
        }
    }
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
        if (label <= 0x70727375)
        {
            if (label != 0x70727375)
            {
                if (label <= 0x6868736d)
                {
                    if (label != 0x6868736d)
                    {
                        if (label <= 0x676d656e)
                        {
                            if (label != 0x676d656e)
                            {
                                switch (label)
                                {
                                case 0x61746f72:
                                    ReadNodeRotation(&sub, node);
                                    break;
                                case 0x65646f6e:
                                    child = ReadBoneBlueprint(&sub);
                                    break;
                                }
                            }
                            else
                            {
                                child = ReadEmitterGroupBlueprint(&sub);
                            }
                        }
                        else
                        {
                            switch (label)
                            {
                            case 0x67746d65:
                                child = ReadEmitterTargetBlueprint(&sub);
                                break;
                            }
                        }
                    }
                    else
                    {
                        child = ReadMeshBlueprint(&sub);
                    }
                }
                else
                {
                    if (label <= 0x6e72746e)
                    {
                        if (label != 0x6e72746e)
                        {
                            switch (label)
                            {
                            case 0x6c727477:
                                child = ReadWeapontrailBlueprint(&sub);
                                break;
                            case 0x6c737274:
                                ReadNodeTranslation(&sub, node);
                                break;
                            }
                        }
                        else
                        {
                            child = ReadTerrainBlueprint(&sub);
                        }
                    }
                    else
                    {
                        switch (label)
                        {
                        case 0x70616e73:
                            child = ReadSnaptoPointBlueprint(&sub);
                            break;
                        }
                    }
                }
            }
            else
            {
                child = ReadUsePointBlueprint(&sub);
            }
        }
        else
        {
            if (label <= 0x746c706e)
            {
                if (label != 0x746c706e)
                {
                    if (label <= 0x746c616e)
                    {
                        if (label != 0x746c616e)
                        {
                            switch (label)
                            {
                            case 0x72706c6e:
                                child = ReadLightProbeBlueprint(&sub);
                                break;
                            }
                        }
                        else
                        {
                            child = ReadAmbientLightBlueprint(&sub);
                        }
                    }
                    else
                    {
                        switch (label)
                        {
                        case 0x746c636e:
                            child = ReadClothBlueprint(&sub);
                            break;
                        }
                    }
                }
                else
                {
                    child = ReadPointLightBlueprint(&sub);
                }
            }
            else
            {
                switch (label)
                {
                case 0x746d656e:
                    child = ReadEmitterBlueprint(&sub);
                    break;
                case 0x74727078:
                    ReadExport(&sub, node);
                    break;
                case 0x74737263:
                    child = ReadCrustBlueprint(&sub);
                    break;
                }
            }
        }

        if (child)
        {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->size() != 0)
        --path->last;
    return node;
}
