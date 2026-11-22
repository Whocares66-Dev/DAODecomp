#include "XMLParser2/XMLBuilderBase.h"
#include "GraphicsStructures/XMLBuilder.h"
#include "ResourceHandle.h"

// XMLBuilderBase already provides the legacy wstring used by its interface.
#define wstring internal_wstring
#include <vector>
#undef wstring

// Add declarations used here that are missing in the partial GFF header.
#define GetTemplateView(...) GetTemplateView(__VA_ARGS__); __if_not_exists(File::AddDwordArray) { int AddDwordArray(unsigned int, unsigned int, void*); }
#define AddString(arg) AddString(arg); void* GetRootRef(void*)
#include "Gff4/FlatRef.h"
#undef AddString
#undef GetTemplateView
extern int g_meshChunkTemplate;

namespace Multithreading {
template<class T> struct SynchSafePointer : ResourceHandle {
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace std {
template<> GraphicsStructures::XMLBuilder*& vector<GraphicsStructures::XMLBuilder*>::back();

// This instantiation uses the raw-pointer begin() ABI at 0x005C91F0.
template<> class vector<void*> : public _Vector_val<void*, allocator<void*> > {
public:
    void** begin();
    allocator<void*>::size_type size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
private:
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    T* At(unsigned int index);
};
}

namespace GraphicsStructures {
struct MeshChunkXMLBuilder;
struct StreamDataXMLBuilder;

struct MeshXMLBuilder : XMLBuilder {
    virtual void AddChunk(MeshChunkXMLBuilder*);
    virtual Multithreading::SynchSafePointer<int> TakeModel();
};

struct MeshChunkXMLBuilder : XMLBuilder {
    virtual void vf0C(const std::wstring&);
    virtual void* TakeMeshChunk();
    virtual void AddStream(StreamDataXMLBuilder*);
    char pad8[0x64 - 8];
    int unk64;
    int unk68;
    int unk6C;
    char pad70[4];
    bool unk74;
};

struct StreamDataXMLBuilder : XMLBuilder {
    virtual void SetIsIndexData();
    virtual void SetHasSemantic();
    virtual void vf14(int);
    virtual bool HasSemantic();
    virtual void vf1C();
    virtual void vf20();
    virtual bool vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual int vf30();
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
    virtual void SetDword_0x5C(int v);
    char pad8[0x40 - 8];
    int unk40;
    char pad44[0x4c - 0x44];
    void* unk4C;
    char pad50[0x59 - 0x50];
    bool unk59;
};

class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    ResourceHandle unk8;
    void* unk10;
    bool unk14;
    int pad18;
    ECBase::ECDynArray<XMLBuilder*> unk1C;
    bool unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    Gff4::FlatFile unk44;
    char flatFileTail[0xac - sizeof(Gff4::FlatFile)];
    std::vector<void*> unkF0;
    void EndElement(const wchar_t* name);
};
}

// FUNCTION: 0x00580D60
void GraphicsStructures::MeshBuilderXML2::EndElement(const wchar_t* name)
{
    if (_wcsicmp(name, L"Meta") == 0) {
        unk2C = false;
        return;
    }
    XMLBuilder* current = unk1C.back();
    int type = current->unk4;
    if (type == 1) {
        MeshXMLBuilder* p = static_cast<MeshXMLBuilder*>(unk1C.back());
        p->Finish();
        unk8 = p->TakeModel();
        unsigned int count = unkF0.size();
        unsigned int id = unk44.AddDwordArray(g_meshChunkTemplate, count, unkF0.begin());
        int rootBuf[3];
        int viewBuf[4];
        Gff4::FlatRef* root = static_cast<Gff4::FlatRef*>(unk44.GetRootRef(rootBuf));
        root->SetOffsetField(static_cast<Gff4::TemplateView*>(root->GetTemplateView(viewBuf))->FindFieldById(0x1f55), id);
        unk14 = true;
        delete p;
    } else if ((current = unk1C.back())->unk4 == 2) {
        MeshChunkXMLBuilder* p = static_cast<MeshChunkXMLBuilder*>(unk1C.back());
        p->Finish();
        unk34 = p->unk64;
        unk38 = p->unk68;
        unk3C = p->unk6C;
        if (!p->unk74) {
            static_cast<MeshXMLBuilder*>(*unk1C.At(0))->AddChunk(p);
        } else {
            delete p;
        }
    } else if ((current = unk1C.back())->unk4 == 4) {
        StreamDataXMLBuilder* p = static_cast<StreamDataXMLBuilder*>(unk1C.back());
        p->unk4C = unk10;
        if (p->HasSemantic() == true) {
            unk40 = unk40 > p->vf30() ? unk40 : p->vf30();
        }
        if (p->vf24() == true)
            p->SetDword_0x5C(unk40);
        p->Finish();
        if (p->unk59 == 0) {
            XMLBuilder** e = unk1C.At(unk1C.size() - 2);
            static_cast<MeshChunkXMLBuilder*>(*e)->AddStream(p);
        } else {
            delete p;
        }
    }
    unk1C.pop_back();
}

