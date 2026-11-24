#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

// out of line in the exe
template<> void std::vector<Gff4::Template>::push_back(const Gff4::Template& value);

namespace Gff4 {

class File {
public:
    Template MakeSortedStruct(Template def);
};

class FlatFile {
public:
    char pad0[0x1c];
    ECBase::ECDynArray<Template> templates;
    int AddSortedTemplate(const Template* def);
    // the sorted copy is the call's temporary: its address stays in a register and it dies after the add
    __forceinline int AddUnique(const Template& sorted)
    {
        int idx = templates.IndexOf((void*)&sorted);
        if (idx == -1) {
            idx = templates.size();
            templates.push_back(sorted);
        }
        return idx;
    }
};
}

// FUNCTION: 0x0056F010
int Gff4::FlatFile::AddSortedTemplate(const Template* def)
{
    return AddUnique(((Gff4::File*)this)->MakeSortedStruct(*def));
}
