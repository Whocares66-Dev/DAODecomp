// Candidate for 0x00591460 GraphicsStructures::ReadCrustBlueprint.

namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    __declspec(noalias) void push_back(const T& value);
};
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

#include "Graphics/IMemoryFootprint.h"
#include "Gff4/TemplateView.h"
// StructReader.h has partial declarations for the view and string.
#define TemplateView ReaderTemplateView
#define wstring ReaderWString
#include "Gff4/StructReader.h"
#undef wstring
#undef TemplateView
#include <intrin.h>
#pragma intrinsic(_WriteBarrier, _ReadBarrier)

namespace Multithreading {
template<class T> class SynchSafePointer;
template<> class SynchSafePointer<void> {
public:
    void* target;
    unsigned char weak;
    SynchSafePointer(const SynchSafePointer& other);
};
template<class T> class SynchSafePointer : public SynchSafePointer<void> {
public:
    __forceinline SynchSafePointer(const SynchSafePointer& other) : SynchSafePointer<void>(other) {}
};
}
class ObjectNode;
namespace Gff4 {
class Block;
class StructReader;
struct GenericRef {
    Block* block;
    unsigned int size;
    unsigned int offset;
    unsigned int type;
    StructReader GetStructReader();
};
struct ListPtr {
    unsigned int* data;
    Block* block;
    unsigned int size;
    unsigned int count() const { return data ? *data : 0; }
    __forceinline GenericRef GetElement(unsigned int* p) const {
        unsigned int offset = p[1];
        _ReadBarrier();
        GenericRef r;
        r.block = block;
        r.size = size;
        r.offset = offset;
        r.type = (unsigned short)p[0];
        return r;
    }
};
// Both value-returning methods use a hidden output pointer on x86.
typedef TemplateView (StructReader::*ReadView)();
typedef std::wstring (StructReader::*ReadName)(unsigned int, const std::wstring&);
}

class GraphicsStructures {
public:
    class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
    public:
        virtual ~ObjectNodeBlueprint();
        virtual void GetMemoryFootprint(int*, int*);
        virtual ObjectNode* Instantiate(void** cursor, void* context, void* owner, void* target, void* a5, void* a6);
        virtual int GetNodeSize();
        virtual int GetTreeSize(int arg);
        virtual int GetFilteredTreeSize();
        virtual void ResolveTargetNode(void* model, void* emitter);
        virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
        virtual void vf20();
        virtual void CollectMaterialNames(std::vector<std::wstring>* names);
        virtual bool GetUseVariationTint();
        virtual void CollectResourceFootprint(void* collector);
        virtual void vf30();
        virtual void vf34();
        virtual void vf38();
        virtual void vf3C();
        virtual void vf40();
        virtual void vf44();
        virtual void vf48();
        virtual void vf4C();
        virtual void vf50();
        virtual void vf54();
        virtual void vf58();
        virtual void vf5C();
        virtual void vf60();
        virtual void vf64();
        virtual void vf68();
        virtual void vf6C();
        virtual void vf70();
        virtual void vf74();
        virtual void vf78();
        virtual void vf7C();
        virtual void vf80();
        virtual void vf84();
        virtual void vf88();
        virtual void vf8C();
        virtual void vf90();
        virtual void vf94();
        virtual void vf98();
        virtual void vf9C();
        virtual void vfA0();

        ObjectNodeBlueprint();
        char pad0[0xc0 - 4];
        std::wstring name;
        std::wstring name2;
        std::vector<ObjectNodeBlueprint*> children;
        char pad1[0x130 - 0xc0 - 2*sizeof(std::wstring) - sizeof(std::vector<ObjectNodeBlueprint*>)];
    };

    class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint {
    public:
        int unk130;
        char pad134[12];
        virtual ~ObjectNodeCrustBlueprint();
        virtual void GetMemoryFootprint(int*, int*);
        virtual ObjectNode* Instantiate(void** cursor, void* context, void* owner, void* target, void* a5, void* a6);
        virtual int GetNodeSize();
        virtual int GetTreeSize(int arg);
        virtual void vf50();
        virtual void vf8C();
        virtual int GetHookID();
        virtual ObjectNode* InstantiateHook(void** cursor, void* context, void* owner, void* a4, void* a5, void* a6);
        ObjectNodeCrustBlueprint() : ObjectNodeBlueprint() { unk130 = -1; }
    };

    ObjectNodeBlueprint* ReadCrustBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadUsePointBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadMeshBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadEmitterGroupBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadBoneBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadEmitterTargetBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadTerrainBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadWeapontrailBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadSnaptoPointBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadPointLightBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadAmbientLightBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadLightProbeBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadClothBlueprint(Gff4::StructReader* structReader);
    ObjectNodeBlueprint* ReadEmitterBlueprint(Gff4::StructReader* structReader);
    bool ReadExport(Gff4::StructReader* reader, ObjectNodeBlueprint* node);
    bool ReadNodeTranslation(Gff4::StructReader* reader, ObjectNodeBlueprint* node);
    bool ReadNodeRotation(Gff4::StructReader* reader, ObjectNodeBlueprint* node);
    bool ReadNodeBoundingBox(Gff4::StructReader* reader, Multithreading::SynchSafePointer<ObjectNode> nodePtr);
    char pad0[0x10];
    std::vector<unsigned int> indices;
    int unk20;
    Multithreading::SynchSafePointer<ObjectNode> nodePtr;
};

// FUNCTION: 0x00591460
GraphicsStructures::ObjectNodeBlueprint* GraphicsStructures::ReadCrustBlueprint(Gff4::StructReader* reader)
{
    unsigned int tag = 0x17;
    std::vector<unsigned int>* indices = &this->indices;
    indices->push_back(tag);
    ObjectNodeCrustBlueprint* node = new ObjectNodeCrustBlueprint;
    if (node == 0) {
        return 0;
    }
    Gff4::ReadName readName = reinterpret_cast<Gff4::ReadName>(&Gff4::StructReader::ReadWStringById);
    Gff4::ReadView readView = reinterpret_cast<Gff4::ReadView>(&Gff4::StructReader::GetTemplateView);
    node->name = (reader->*readName)(6000, std::wstring());
    unsigned char defaultValue = 0;
    void* field = (reader->*readView)().FindFieldById(0x185b);
    unsigned char crustType = reader->ReadByte(field, &defaultValue);
    node->unk130 = crustType;
    ObjectNodeBlueprint* child = 0;
    Gff4::ListPtr list;
    reader->GetListPtrById(&list, 0x1b57);
    unsigned int& remaining = tag;
    unsigned int n = list.count();
    _WriteBarrier();
    if (n > 0) {
        unsigned int* p = list.data + 1;
        remaining = n;
        do {
            Gff4::StructReader sr = list.GetElement(p).GetStructReader();
            unsigned int label = (sr.*readView)().GetLabel();
            switch (label) {
            case 0x72747461: // attr
                goto checkChild;
            case 0x65646f6e: // node
                child = ReadBoneBlueprint(&sr);
                break;
            case 0x61746f72: // rota
                ReadNodeRotation(&sr, node);
                break;
            case 0x676d656e: // nemg
                child = ReadEmitterGroupBlueprint(&sr);
                break;
            case 0x67746d65: // emtg
                child = ReadEmitterTargetBlueprint(&sr);
                break;
            case 0x6868736d: // mshh
                child = ReadMeshBlueprint(&sr);
                break;
            case 0x6e72746e: // ntrn
                child = ReadTerrainBlueprint(&sr);
                break;
            case 0x6c737274: // trsl
                ReadNodeTranslation(&sr, node);
                break;
            case 0x6c727477: // wtrl
                child = ReadWeapontrailBlueprint(&sr);
                break;
            case 0x70616e73: // snap
                child = ReadSnaptoPointBlueprint(&sr);
                break;
            case 0x72706c6e: // nlpr
                child = ReadLightProbeBlueprint(&sr);
                break;
            case 0x70727375: // usrp
                child = ReadUsePointBlueprint(&sr);
                break;
            case 0x746c616e: // nalt
                child = ReadAmbientLightBlueprint(&sr);
                break;
            case 0x746c636e: // nclt
                child = ReadClothBlueprint(&sr);
                break;
            case 0x746c706e: // nplt
                child = ReadPointLightBlueprint(&sr);
                break;
            case 0x74737263: // crst
                child = ReadCrustBlueprint(&sr);
                break;
            case 0x74727078: // xprt
                ReadExport(&sr, node);
                break;
            case 0x746d656e: // nemt
                child = ReadEmitterBlueprint(&sr);
                break;
            case 0x786f6262: // bbox
                ReadNodeBoundingBox(&sr, nodePtr);
                break;
            }
        checkChild:
            if (child != 0) {
                node->children.push_back(child);
                child = 0;
            }
            p += 2;
        } while (--remaining != 0);
    }
    unsigned int stackSize = 0;
    if (indices->first) {
        stackSize = indices->last - indices->first;
    }
    if (stackSize) --indices->last;
    return node;
}
