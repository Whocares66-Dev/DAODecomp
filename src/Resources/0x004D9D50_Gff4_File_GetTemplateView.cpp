extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int allocator;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline const T* getAt(unsigned index) const {
        return index < (first == 0 ? 0u : unsigned(last - first)) ? &(*this)[index] : &s_default;
    }

    __forceinline unsigned size() const {
        return first ? static_cast<unsigned>(last - first) : 0;
    }
    __forceinline const T& operator[](unsigned index) const {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }

};
}

namespace Gff4 {
struct FieldEntry { int a, b, c; };
class Template;
struct View {
    int z0, z1;
    const Template* owner;
    const FieldEntry* field;
};
class Template {
public:
    unsigned templateId;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<FieldEntry> fields;
    View GetView() const;
};
class File {
public:
    int pad0[7];
    std::vector<Template> templates;
    View* GetTemplateView(View* out, unsigned index) const;
};
}

// FUNCTION: 0x004D9D50
Gff4::View* Gff4::File::GetTemplateView(View* out, unsigned index) const {
    View result = templates.getAt(index)->GetView();
    *out = result;
    return out;
}
