#include <new>
#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"
// Supply the nonvirtual operations missing from StructReader.h's partial declarations.
#define other other) throw(); wstring& operator=(const wstring&); wstring(
namespace Gff4 { struct TemplateRecord; }
#define FindFieldById(id) FindFieldById(id); int GetLabel(); int unk0, unk4; TemplateRecord* record; void* fields
#include "Gff4/StructReader.h"
#undef FindFieldById
#undef other

#pragma intrinsic(_ReadBarrier)

namespace std {
template<class T> struct vector {
    void* allocator;
    T* first;
    T* last;
    T* end;

    __declspec(noalias) void push_back(const T&);
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
};
}

namespace Gff4 {
struct ListEntry {
    unsigned short type;
    unsigned short unk2;
    int offset;
};

struct ListRef {
    unsigned* data;
    int unk4, unk8;
};

struct GenericRef {
    int unk0, unk4, offset, type;
    __forceinline GenericRef(int a, int b, int dataOffset, int fieldType)
        : unk0(a), unk4(b), offset(dataOffset), type(fieldType) {}
    void GetStructReader(StructReader* out);
};
}

class GraphicsStructures {
public:
    class ObjectNode;
    struct ObjectNodeBlueprint : Graphics::IMemoryFootprint {
        ObjectNodeBlueprint();
        virtual ~ObjectNodeBlueprint();
        virtual void GetMemoryFootprint(int*, int*);
        virtual ObjectNode* Instantiate(char**, void*, void*, void*, int, int*) = 0;
        virtual unsigned GetNodeSize() = 0;
        char pad4[0xbc];
        std::wstring name;
        std::wstring name2;
        std::vector<ObjectNodeBlueprint*> children;
        char pad108[0x28];
    };

    struct ObjectNodeUsePointBlueprint : ObjectNodeBlueprint {
        ObjectNodeUsePointBlueprint() {}
        virtual ~ObjectNodeUsePointBlueprint();
        virtual void GetMemoryFootprint(int*, int*);
        virtual ObjectNode* Instantiate(char**, void*, void*, void*, int, int*);
        virtual unsigned GetNodeSize();
    };

    char pad0[0x10];
    std::vector<unsigned> stack;

    ObjectNodeBlueprint* ReadBoneBlueprint(Gff4::StructReader*);
    bool ReadNodeRotation(Gff4::StructReader*, ObjectNodeBlueprint*);
    ObjectNodeBlueprint* ReadEmitterGroupBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadEmitterTargetBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadMeshBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadTerrainBlueprint(Gff4::StructReader*);
    bool ReadNodeTranslation(Gff4::StructReader*, ObjectNodeBlueprint*);
    ObjectNodeBlueprint* ReadWeapontrailBlueprint(Gff4::StructReader*);
    ObjectNodeUsePointBlueprint* ReadUsePointBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadLightProbeBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadSnaptoPointBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadAmbientLightBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadClothBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadPointLightBlueprint(Gff4::StructReader*);
    ObjectNodeBlueprint* ReadCrustBlueprint(Gff4::StructReader*);
    bool ReadExport(Gff4::StructReader*, ObjectNodeBlueprint*);
    ObjectNodeBlueprint* ReadEmitterBlueprint(Gff4::StructReader*);
};

// FUNCTION: 0x00590CF0
GraphicsStructures::ObjectNodeUsePointBlueprint*
GraphicsStructures::ReadUsePointBlueprint(Gff4::StructReader* reader)
{
    std::vector<unsigned>* path;
    {
        unsigned tag = 25;
        path = &stack;
        path->push_back(tag);
    }
    ObjectNodeUsePointBlueprint* node = new ObjectNodeUsePointBlueprint;
    if (!node)
        return 0;

    typedef std::wstring (Gff4::StructReader::*ReadName)(unsigned, const std::wstring&);
    ReadName readName = reinterpret_cast<ReadName>(&Gff4::StructReader::ReadWStringById);
    node->name = (reader->*readName)(6000, std::wstring());
    ObjectNodeBlueprint* child = 0;
    Gff4::ListRef list;
    {
        Gff4::ListRef out;
        reader->GetListPtrById(&out, 6999);
        list = out;
    }
    unsigned count = list.data ? *list.data : 0;
    for (unsigned i = 0; i < count; ++i) {
        Gff4::ListEntry* entry = reinterpret_cast<Gff4::ListEntry*>(list.data + 1) + i;
        int dataOffset = entry->offset;
        _ReadBarrier();
        Gff4::StructReader sub;
        Gff4::GenericRef(list.unk4, list.unk8, dataOffset, entry->type).GetStructReader(&sub);

        typedef Gff4::TemplateView (Gff4::StructReader::*ReadView)();
        ReadView readView = reinterpret_cast<ReadView>(&Gff4::StructReader::GetTemplateView);
        unsigned label = (sub.*readView)().GetLabel();
        switch (label) {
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
        if (child) {
            node->children.push_back(child);
            child = 0;
        }
    }
    if (path->size() > 0)
        --path->last;
    return node;
}


