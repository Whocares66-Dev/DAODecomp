#include <string.h>
// XMLBuilderBase supplies this executable's 28-byte wide string declaration.
#define wstring VC8WideString
#include <vector>
#undef wstring
#include "XMLParser2/XMLBuilderBase.h"
#include "Gff4/TemplateView.h"
namespace Gff4 {
class FlatRef;
typedef TemplateView FileTemplateView;
}

// FlatRef.h's legacy view declaration and explicit output buffers predate the
// verified TemplateView. Supply the equivalent return-by-value overloads.
#define TemplateView FlatRefHeaderView
#define GetTemplateView(...) GetTemplateView(__VA_ARGS__); \
    __if_not_exists(File::AllocStructArray) { \
        unsigned int AllocStructArray(unsigned int, int, const void*); \
        FileTemplateView GetTemplateView(unsigned int); \
    }
#define AddString(arg) AddString(arg); \
    int AddSortedTemplate(const unsigned int*); \
    unsigned int SetRootTemplate(void*); \
    FlatRef GetRootRef()
#define SetDwordField(field, value) SetDwordField(field, value); \
    FlatRef() {} FileTemplateView (GetTemplateView)()
#include "Gff4/FlatRef.h"
#undef SetDwordField
#undef AddString
#undef GetTemplateView
#undef TemplateView

// The verified template header omits the inline vector cleanup and type-word constructors.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#define Flag() Flag() const { return ((value >> 29) & 1) != 0; } \
    FieldType(unsigned int word) : value(word) {} \
    FieldType(const FieldType& other) : value(other.value) {} bool HeaderFlag()
#define Z() Z(int) {} Z()
#define fields fields; void AddField(int id, FieldType type, int offset)
#include "Gff4/Template.h"
#undef fields
#undef Z
#undef Flag
#undef end

namespace ECBase {
template<class K, class V> struct ECHashMap {
    V* Find(const K& key);
};
}

namespace Gff4 {
__forceinline Template::Template(unsigned int id)
    : unkC(0), fields((memset(&templateId, 0, 16), 0)) {
    templateId = id;
}

__forceinline void AddStructList(Template& schema, unsigned int id, unsigned int index) {
    schema.AddField(id, FieldType(index | 0xc0000000u));
}

struct StringRef {
    const wchar_t* data;

    __forceinline StringRef(const std::wstring& text) {
        data = static_cast<unsigned int>(text.pad[6]) >= 8
            ? *reinterpret_cast<const wchar_t* const*>(&text.pad[1])
            : reinterpret_cast<const wchar_t*>(&text.pad[1]);
    }
};

__forceinline void WriteString(FlatRef& ref, void* field, const StringRef& name) {
    if (field) {
        ref.SetOffsetField(field, ref.file->AddString(const_cast<StringRef*>(&name)));
    }
}

__forceinline void SetStringField(FlatRef& ref, unsigned int id, const std::wstring& text) {
    void* field = ref.GetTemplateView().FindFieldById(id);
    WriteString(ref, field, StringRef(text));
}

__forceinline FlatRef GetStructListRef(FlatFile* file, unsigned int offset) {
    typedef ECBase::ECHashMap<unsigned int, unsigned int> TypeMap;
    TypeMap* types = reinterpret_cast<TypeMap*>(reinterpret_cast<char*>(file) + 0x40);
    FlatRef list;
    list.file = file;
    list.offset = offset;
    list.field8 = static_cast<unsigned short>(*types->Find(offset));
    return list;
}

__forceinline FlatRef GetStructListElement(const FlatRef& list, unsigned int i) {
    unsigned int size = list.file->GetTemplateView(list.field8).GetStructSize();
    FlatRef element;
    element.Set(list.file, list.field8, size * i + 4 + list.offset);
    return element;
}
}

namespace Animation {
class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        std::wstring name;
        std::wstring text;
        float unk38;
        unsigned int unk3C, unk40, unk44, unk48;
    };
    struct NodeVector {
        int unk0;
        Node* first;
        Node* last;
        Node* end;
        static Node s_default;
        __forceinline unsigned int size() const {
            return first == 0 ? 0 : static_cast<unsigned int>(last - first);
        }
        __forceinline Node& operator[](unsigned int i) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return first[i];
        }
        __forceinline Node& At(unsigned int i) {
            if (i < size()) return (*this)[i];
            return s_default;
        }
    };
    NodeVector nodesA, nodesB;
    std::vector<void*> ptrs;
    std::wstring text;
    int unk54;
    bool FillGff(Gff4::FlatFile*);
};
// FUNCTION: 0x00817EB0
bool AnimationTreeBuilder::FillGff(Gff4::FlatFile* flatFile) {
    Gff4::Template node(0);
    node.unkC.v = 0x1c;
    node.templateId = 0x65646f6e;
    node.AddField(0xfb8, Gff4::FieldType(14), 0);
    node.AddField(0xfb9, Gff4::FieldType(14), 4);
    node.AddField(0xfbb, Gff4::FieldType(4), 8);
    node.AddField(0xfba, Gff4::FieldType(8), 12);
    node.AddField(0xfbc, Gff4::FieldType(4), 16);
    node.AddField(0xfbd, Gff4::FieldType(4), 20);
    node.AddField(0xfbe, Gff4::FieldType(5), 24);
    unsigned int type = flatFile->AddSortedTemplate(&node.templateId);
    Gff4::Template tree(0x65657274);
    tree.AddField(0xfb6, Gff4::FieldType(14));
    Gff4::AddStructList(tree, 0xfb5, type);
    flatFile->SetRootTemplate(&tree);
    Gff4::FlatRef root = flatFile->GetRootRef();
    unsigned int arrayOffset = flatFile->AllocStructArray(type, nodesA.size(), 0);
    Gff4::FlatRef array = Gff4::GetStructListRef(flatFile, arrayOffset);
    for (unsigned i = 0; i < nodesA.size(); ++i) {
        Node& n = nodesA.At(i);
        Gff4::FlatRef ref = Gff4::GetStructListElement(array, i);
        Gff4::SetStringField(ref, 0xfb8, n.name);
        Gff4::SetStringField(ref, 0xfb9, n.text);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbb), &n.unk3C);
        ref.SetFloatField(ref.GetTemplateView().FindFieldById(0xfba), &n.unk38);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbc), &n.unk40);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbd), &n.unk44);
        ref.SetDwordField(ref.GetTemplateView().FindFieldById(0xfbe), &n.unk48);
    }
    root.SetOffsetField(root.GetTemplateView().FindFieldById(0xfb5), arrayOffset);
    Gff4::SetStringField(root, 0xfb6, text);
    return true;
}
}
