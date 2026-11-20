#include <vector>

namespace Gff4 {
struct FieldEntry { int a; int b; int c; };
class Template;

class TemplateView {
public:
    int z0;
    int z1;
    const Template* owner;
    const FieldEntry* field;
    TemplateView(const Template* o, const FieldEntry* f) : z0(0), z1(0), owner(o), field(f) {}
    int GetLabel();
};

class Template {
public:
    unsigned int templateId;
    int fieldCount;
    int unk8;
    int unkC;
    std::vector<FieldEntry> fields;
    TemplateView GetView() const
    {
        const std::vector<FieldEntry>& v = fields;
        return TemplateView(this, v.size() != 0 ? &*v.begin() : 0);
    }
};
}

namespace std {
template<> class vector<Gff4::Template> {
public:
    static Gff4::Template s_default;
    int alval;
    Gff4::Template* _Myfirst;
    Gff4::Template* _Mylast;
    Gff4::Template* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
};
}

namespace Gff4 {
class File {
public:
    char pad0[0x1c];
    std::vector<Template> templates;
    TemplateView GetTemplateView(unsigned int i) const
    {
        const Template& t = i < templates.size() ? templates._Myfirst[i] : std::vector<Template>::s_default;
        return t.GetView();
    }
    int FindTemplateByLabel(unsigned int label);
};
}

// FUNCTION: 0x004DA6B0
int Gff4::File::FindTemplateByLabel(unsigned int label)
{
    unsigned int n = templates.size();
    for (unsigned int i = 0; i < n; ++i) {
        if (label == (unsigned int)GetTemplateView(i).GetLabel()) {
            return (int)i;
        }
    }
    return -1;
}
