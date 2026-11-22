// Isolate the legacy helper declarations supplied by the verified headers.
#define _Iterator_base StreamIteratorBase
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#undef _Iterator_base

#define wstring XMLParser2Wstring
#include "XMLParser2/XMLBuilderBase.h"
#undef wstring
#include "ResourceHandle.h"

#define wstring internal_wstring
#include <vector>
#undef wstring
namespace MeshChunkHeaderStd { using std::vector; }
#define std MeshChunkHeaderStd
#define XMLBuilder MeshChunkXMLBuilderBase
#define XMLNodeBuilder MeshChunkXMLNodeBuilder
#define StreamDataXMLBuilder MeshChunkStreamDataDeclaration
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#undef StreamDataXMLBuilder
#undef XMLNodeBuilder
#undef XMLBuilder
#undef std

// Complete the partial file API without replacing the verified FlatRef.
#define TemplateView PartialTemplateView
#define FlatRef PartialFlatRef
#define GetTemplateView(...) GetTemplateView(__VA_ARGS__); __if_not_exists(File::AddDwordArray) { int AddDwordArray(unsigned int, unsigned int, void*); }
#define AddString(arg) AddString(arg); void* GetRootRef(void*)
#include "Gff4/FlatRef.h"
#undef AddString
#undef GetTemplateView
#undef FlatRef
#undef TemplateView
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
        MeshChunkXMLBuilder* p = reinterpret_cast<MeshChunkXMLBuilder*>(unk1C.back());
        p->Finish();
        unk34 = p->s3.a;
        unk38 = p->s3.b;
        unk3C = p->s3.c;
        if (!p->unk74) {
            static_cast<MeshXMLBuilder*>(*unk1C.At(0))->AddChunk(p);
        } else {
            delete p;
        }
    } else if ((current = unk1C.back())->unk4 == 4) {
        StreamDataXMLBuilder* p = static_cast<StreamDataXMLBuilder*>(unk1C.back());
        p->unk4C = reinterpret_cast<int>(unk10);
        if (p->HasSemantic() == true) {
            unk40 = unk40 > p->vf30() ? unk40 : p->vf30();
        }
        // IsSignaled is slot 9; its partial header still declares a void result.
        if (reinterpret_cast<bool (__thiscall*)(StreamDataXMLBuilder*)>((*reinterpret_cast<void***>(p))[9])(p) == true)
            p->SetDword_0x5C(unk40);
        p->Finish();
        if (p->unk59 == 0) {
            XMLBuilder** e = unk1C.At(unk1C.size() - 2);
            reinterpret_cast<MeshChunkXMLBuilder*>(*e)->AddStream(reinterpret_cast<ChunkElement*>(p));
        } else {
            delete p;
        }
    }
    unk1C.pop_back();
}

