#include <windows.h>
#include "Gff4/TemplateView.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    bool empty() const { return size() == 0; }
    const T& front() const
    {
        T* p = _Myfirst;
        if (!(_Myfirst <= p && p <= _Mylast)) _invalid_parameter_noinfo();
        if (!(p < _Mylast)) _invalid_parameter_noinfo();
        return *p;
    }
};
}

namespace Gff4 {

class FlatRef;

class File {
public:
    int pad0[0x2c / 4];
    std::vector<unsigned char> data; // +0x2c
    TemplateView* GetTemplateView(TemplateView* out, unsigned int index);
    unsigned int AllocStructArray(unsigned int templateIndex, int count, const void* data);
};

struct VertexDeclarationViews {
    Gff4::TemplateView method;
    Gff4::TemplateView element;
    Gff4::TemplateView usage;
    Gff4::TemplateView offset;
    Gff4::TemplateView usageIndex;
    Gff4::TemplateView type;
    Gff4::TemplateView stream;
};

struct FlatListRef {
    File* file;
    int offset;
    unsigned int index;
    __forceinline void GetElement(FlatRef& ref, unsigned int i, TemplateView& view);
    unsigned int GetCount()
    {
        if (offset == -1) return 0;
        const unsigned char* base;
        File* f = file;
        unsigned char* first = f->data._Myfirst;
        if (first != 0) {
            unsigned char* last = f->data._Mylast;
            unsigned char** end = &f->data._Mylast;
            if (last - first != 0) {
                if (!(first <= last)) _invalid_parameter_noinfo();
                if (!(first < *end)) _invalid_parameter_noinfo();
                base = first;
            } else {
                base = 0;
            }
        } else {
            base = 0;
        }
        return *(unsigned int*)(base + offset);
    }
};

class FlatFile : public File {
public:
    FlatListRef* GetOffsetFirstRefAt(FlatListRef* out, unsigned int offset);
};

class FlatRef {
public:
    FlatFile* file;
    unsigned int index;
    unsigned int offset;
    void* Set(unsigned int file, unsigned int index, unsigned int offset);
    TemplateView GetTemplateView();
    TemplateView* GetTemplateView(TemplateView* out);
    void SetOffsetField(void* field, unsigned int value);
    void SetDwordField(void* field, const unsigned int& v);
};

__forceinline void FlatListRef::GetElement(FlatRef& ref, unsigned int i, TemplateView& view)
{
    ref.Set((unsigned int)file, index,
            file->GetTemplateView(&view, index)->GetStructSize() * i + offset + 4);
}

}

extern unsigned int g_meshVertexDeclaratorTemplate;

namespace GraphicsStructures {

enum DeclType { DECLTYPE_FORCE_DWORD = 0x7fffffff };
enum DeclUsage { DECLUSAGE_FORCE_DWORD = 0x7fffffff };

struct VertexDeclarator {
    unsigned int stream;     // 8026
    unsigned int offset;     // 8027
    DeclType type;           // 8028
    DeclUsage usage;         // 8029
    unsigned int usageIndex; // 8030
    unsigned int method;     // 8031
};

__forceinline unsigned int AllocStructList(Gff4::File* file, unsigned int templateIndex, unsigned int count)
{
    return file->AllocStructArray(templateIndex, count, 0);
}

__forceinline void WriteVertexDeclaratorElement(const VertexDeclarator& e, Gff4::FlatRef& ref, unsigned int& value, Gff4::VertexDeclarationViews& views)
{
    ref.SetDwordField(ref.GetTemplateView(&views.stream)->FindFieldById(0x1f5a), e.stream);
    ref.SetDwordField(ref.GetTemplateView(&views.offset)->FindFieldById(0x1f5b), e.offset);
    ref.SetDwordField(ref.GetTemplateView(&views.type)->FindFieldById(0x1f5c), (value = e.type));
    ref.SetDwordField(ref.GetTemplateView(&views.usage)->FindFieldById(0x1f5d), (value = e.usage));
    ref.SetDwordField(ref.GetTemplateView(&views.usageIndex)->FindFieldById(0x1f5e), e.usageIndex);
    ref.SetDwordField(ref.GetTemplateView(&views.method)->FindFieldById(0x1f5f), e.method);
}

class MeshChunkXMLBuilder {
public:
    int pad0[6];     // +0x00 .. +0x17
    void* meshChunk; // +0x18
    int pad1[23];    // +0x1c .. +0x77
    Gff4::FlatRef flatRef; // +0x78
    void WriteVertexDeclarators(const VertexDeclarator* declarators, unsigned int count);
};

}

// FUNCTION: 0x0057FBE0
void GraphicsStructures::MeshChunkXMLBuilder::WriteVertexDeclarators(const VertexDeclarator* declarators, unsigned int count)
{
    Gff4::VertexDeclarationViews views;
    struct {
        Gff4::FlatListRef list;
        unsigned int offset;
    } output;
    output.offset = AllocStructList(flatRef.file, g_meshVertexDeclaratorTemplate, count);
    flatRef.file->GetOffsetFirstRefAt(&output.list, output.offset);
    for (unsigned int i = 0; i < output.list.GetCount(); ++i) {
        struct { unsigned int value; Gff4::FlatRef ref; } work;
        output.list.GetElement(work.ref, i, views.element);
        WriteVertexDeclaratorElement(declarators[i], work.ref, work.value, views);
    }
    flatRef.SetOffsetField(flatRef.GetTemplateView(&views.method)->FindFieldById(0x1f59), output.offset);
}
