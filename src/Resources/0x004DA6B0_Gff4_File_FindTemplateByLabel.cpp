#include <vector>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

inline Gff4::View Gff4::Template::GetView() const
{
    const std::vector<FieldEntry>& v = reinterpret_cast<const std::vector<FieldEntry>&>(fields);
    return View(this, v.size() != 0 ? &*v.begin() : 0);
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
        View v = t.GetView();
        TemplateView result;
        result.unk0 = v.z0;
        result.unk4 = v.z1;
        result.record = reinterpret_cast<TemplateRecord*>(const_cast<Template*>(v.owner));
        result.fields = const_cast<FieldEntry*>(v.field);
        return result;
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
