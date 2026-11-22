#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<> class vector<Gff4::Template, allocator<Gff4::Template> > {
public:
    int allocator;
    Gff4::Template* first;
    Gff4::Template* last;
    Gff4::Template* end;
    static Gff4::Template s_default;

    __forceinline const Gff4::Template* getAt(unsigned index) const {
        return index < (first == 0 ? 0u : unsigned(last - first)) ? &(*this)[index] : &s_default;
    }

    __forceinline unsigned size() const {
        return first ? static_cast<unsigned>(last - first) : 0;
    }
    __forceinline const Gff4::Template& operator[](unsigned index) const {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }
};
}

namespace Gff4 {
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
