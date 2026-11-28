#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h"

#include "Physics/MemoryStream.h"
#define GetListPtrById(...)                                                                                            \
    GetListPtrByIdDeclaration();                                                                                       \
    __declspec(noalias) void *GetListPtrById(__VA_ARGS__)
#include "Gff4/StructReader.h"
#undef GetListPtrById
#include "StdWString.h"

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

__forceinline void *FieldById(Gff4::StructReader *reader, unsigned id)
{
    Gff4::TemplateView view;
    return ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(id);
}
__forceinline int Label(Gff4::StructReader *reader)
{
    Gff4::TemplateView view;
    return ((Gff4::TemplateView *)reader->GetTemplateView(&view))->GetLabel();
}
// The explicit output buffer is the ABI's hidden string return parameter.
typedef ECBase::ECString (Gff4::StructReader::*StringReader)(unsigned, const ECBase::ECString &);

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

    struct ClothDescription
    {
        ClothDescription();
        int pad0[8];
        float values[11];
        unsigned unk4C;
        __declspec(align(16)) struct Vec
        {
            float x, y, z, w;
        } vector;
        float unk60, unk64;
        int unk68;
        unsigned unk6C, unk70;
        int pad74[29];
        Physics::MemoryStream *unkE8;
        int padEC[9];
    };
    struct ObjectNodeClothBlueprint : ObjectNodeBlueprint
    {
        ObjectNodeClothBlueprint();
        virtual ~ObjectNodeClothBlueprint();
        virtual void GetMemoryFootprint(int *, int *);
        virtual ObjectNode *Instantiate(char **, void *, void *, void *, int, int *);
        virtual unsigned GetNodeSize();

        ECBase::ECString unk130, unk14C, unk168;
        bool unk184;
        char pad185[3];
        ClothDescription *unk188;
        int pad18C[5];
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
    bool ReadClothMeshGroup(Gff4::StructReader *, ObjectNodeBlueprint *);
    bool ReadClothAttachmentList(Gff4::StructReader *, ObjectNodeBlueprint *);
    ObjectNodeBlueprint *ReadEmitterBlueprint(Gff4::StructReader *);
};

__forceinline void SetClothFlag(unsigned &flags, unsigned mask, bool value)
{
    if (value)
        flags |= mask;
    else
        flags &= ~mask;
}

// FUNCTION: 0x005918A0
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ReadClothBlueprint(Gff4::StructReader *reader)
{
    std::vector<unsigned> *path;
    {
        unsigned tag = 13;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeClothBlueprint *node = new ObjectNodeClothBlueprint;
    if (!node)
        return 0;

    ClothDescription *cloth = new ClothDescription;
    if (!cloth)
    {
        delete node;
        return 0;
    }
    node->unk188 = cloth;
    node->name =
        (reader->*reinterpret_cast<StringReader>(&Gff4::StructReader::ReadWStringById))(6000, ECBase::ECString());
    node->unk130 =
        (reader->*reinterpret_cast<StringReader>(&Gff4::StructReader::ReadWStringById))(0x1774, ECBase::ECString());
    node->unk14C =
        (reader->*reinterpret_cast<StringReader>(&Gff4::StructReader::ReadWStringById))(0x1771, ECBase::ECString());
    node->unk168 =
        (reader->*reinterpret_cast<StringReader>(&Gff4::StructReader::ReadWStringById))(0x1772, ECBase::ECString());
    unsigned char zeroByte;
    unsigned char &b = zeroByte;
    b = 0;

    {
        void *field = FieldById(reader, 0x1820);
        node->unk184 = reader->ReadByte(field, &b) != 0;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1833);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[0] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1834);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[1] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1835);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[2] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1836);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[3] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1837);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[4] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1838);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[5] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1839);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[6] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x183a);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[7] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x183b);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[8] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x183c);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[9] = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x183d);
        zero = reader->ReadFloat(field, &zero);
        cloth->values[10] = zero;
    }
    {
        unsigned zero = 0;
        cloth->unk4C = reader->ReadDword((unsigned *)FieldById(reader, 0x183e), &zero);
    }
    {
        struct __declspec(align(16))
        {
            float x, y, z;
        } zero = {0.0, 0.0, 0.0};
        ClothDescription::Vec v;
        reader->ReadFloatVector3(&v, FieldById(reader, 0x183f), &zero.x);
        *(__m128 *)&cloth->vector = *(__m128 *)&v;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1840);
        zero = reader->ReadFloat(field, &zero);
        cloth->unk60 = zero;
    }
    {
        struct
        {
            float value;
            int pad4;
        } storage;
        float &zero = storage.value;
        zero = 0.0f;
        void *field = FieldById(reader, 0x1841);
        zero = reader->ReadFloat(field, &zero);
        cloth->unk64 = zero;
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1843);
        SetClothFlag(cloth->unk70, 0x1, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1844);
        SetClothFlag(cloth->unk70, 0x2, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1845);
        SetClothFlag(cloth->unk70, 0x4, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1846);
        SetClothFlag(cloth->unk70, 0x8, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1847);
        SetClothFlag(cloth->unk70, 0x10, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1848);
        SetClothFlag(cloth->unk70, 0x20, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1849);
        SetClothFlag(cloth->unk70, 0x40, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x184a);
        SetClothFlag(cloth->unk70, 0x80, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x184b);
        SetClothFlag(cloth->unk70, 0x100, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x184c);
        SetClothFlag(cloth->unk70, 0x200, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x184d);
        SetClothFlag(cloth->unk70, 0x800, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x184e);
        SetClothFlag(cloth->unk70, 0x1000, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x184f);
        SetClothFlag(cloth->unk70, 0x2000, reader->ReadByte(field, &zeroByte) != 0);
    }
    {
        zeroByte = 0;
        void *field = FieldById(reader, 0x1850);
        SetClothFlag(cloth->unk70, 0x4000, reader->ReadByte(field, &zeroByte) != 0);
    }
    unsigned flags = 0;
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17af);
        flags = reader->ReadByte(field, &zeroByte) ? ~0u : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b0);
        reader->ReadByte(field, &zeroByte);
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b1);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x1 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b2);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x2 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b3);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x4 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b4);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x8 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b5);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x20 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x17b6);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x1000000 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x18a1);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x2000000 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x1885);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x100 : 0;
    }
    zeroByte = 0;
    {
        void *field = FieldById(reader, 0x1897);
        flags |= reader->ReadByte(field, &zeroByte) ? 0x10000 : 0;
    }
    if (flags)
        flags |= 0x80000000;
    cloth->unk6C = flags;
    cloth->unkE8 = new Physics::MemoryStream;
    {
        int list[2];
        reader->MakeListReader(list, FieldById(reader, 0x1858));
        Physics::MemoryStream *stream = cloth->unkE8;
        stream->storeBuffer(list[0] + list[1] + 4, list[0] && list[1] != -1 ? *(int *)(list[0] + list[1]) : 0);
    }
    ObjectNodeBlueprint *child = 0;
    Gff4::ListRef list;
    reader->GetListPtrById(&list, 6999);
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Gff4::ListEntry *entry = reinterpret_cast<Gff4::ListEntry *>(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();

        Gff4::StructReader sub;
        Gff4::GenericRef(list.unk4, list.unk8, dataOffset, entry->type).GetStructReader(&sub);

        unsigned label = Label(&sub);
        switch (label)
        {
        case 0x6c746163:
            ReadClothAttachmentList(&sub, node);
            break;
        case 0x7267736d:
            ReadClothMeshGroup(&sub, node);
            break;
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
