#include "XMLParser2/XMLBuilderBase.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
extern int g_meshChunkTemplate;

namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct ResourceHandle {
    int pad[2];
    ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>& src);
};

namespace std {
template<class T> struct vector {
    int pad0;
    T* first;
    T* last;
    T* begin();
    unsigned int size();
    T* back();
    bool empty() const { return (first == 0 ? 0 : last - first) == 0; }
    void pop_back() { if (!empty()) --last; }
};
template<> struct vector<void*> {
    int pad0;
    void** first;
    void** last;
    void** begin();
    unsigned int size() const { return first == 0 ? 0 : last - first; }
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    T* At(unsigned int index);
};
}

namespace Gff4 {

struct FlatRef {
    TemplateView* GetTemplateView(void* out);
    void SetOffsetField(void* field, unsigned int value);
};
struct File {
    int pad[43];
    unsigned int AddDwordArray(unsigned int typeId, unsigned int count, void* data);
};
struct FlatFile : public File {
    FlatRef* GetRootRef(void* out);
};
}

namespace GraphicsStructures {
struct XMLBuilder {
    virtual void vf00(int flag);
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(XMLBuilder* b);
    virtual Multithreading::SynchSafePointer<int> vf10();
    virtual void vf14(XMLBuilder* b);
    virtual bool vf18();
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
    virtual void vf80(int v);
    int unk4;
    char pad8[0x40 - 8];
    int unk40;
    char pad44[0x4c - 0x44];
    void* unk4C;
    char pad50[0x59 - 0x50];
    bool unk59;
    char pad5A[0x64 - 0x5A];
    int unk64;
    int unk68;
    int unk6C;
    char pad70[4];
    bool unk74;
};

class MeshBuilderXML2 : public XMLParser2::XMLBuilderBase {
public:
    ResourceHandle unk8;
    void* unk10;
    bool unk14;
    int pad18;
    ECBase::ECDynArray<XMLBuilder*> unk1C;
    int pad28;
    bool unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    Gff4::FlatFile unk44;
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
    XMLBuilder* current = *unk1C.back();
    int type = current->unk4;
    if (type == 1) {
        XMLBuilder* p = *unk1C.back();
        p->vf08();
        unk8 = p->vf10();
        unsigned int count = unkF0.size();
        unsigned int id = unk44.AddDwordArray(g_meshChunkTemplate, count, unkF0.begin());
        int rootBuf[3];
        int viewBuf[4];
        Gff4::FlatRef* root = unk44.GetRootRef(rootBuf);
        root->SetOffsetField(root->GetTemplateView(viewBuf)->FindFieldById(0x1f55), id);
        unk14 = true;
        p->vf00(1);
    } else if ((current = *unk1C.back())->unk4 == 2) {
        XMLBuilder* p = *unk1C.back();
        p->vf08();
        unk34 = p->unk64;
        unk38 = p->unk68;
        unk3C = p->unk6C;
        if (!p->unk74) {
            (*unk1C.At(0))->vf0C(p);
        } else {
            p->vf00(1);
        }
    } else if ((current = *unk1C.back())->unk4 == 4) {
        XMLBuilder* p = *unk1C.back();
        p->unk4C = unk10;
        if (p->vf18() == true) {
            unk40 = unk40 > p->vf30() ? unk40 : p->vf30();
        }
        if (p->vf24() == true)
            p->vf80(unk40);
        p->vf08();
        if (p->unk59 == 0) {
            XMLBuilder** e = unk1C.At(unk1C.size() - 2);
            (*e)->vf14(p);
        } else {
            p->vf00(1);
        }
    }
    unk1C.pop_back();
}

