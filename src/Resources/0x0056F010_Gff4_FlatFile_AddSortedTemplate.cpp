#include "Gff4/FlatFile.h"

namespace Gff4 {
// the sorted copy is the call's temporary: its address (the returned pointer) stays in a register while it is looked
// up and added, and it dies after the add
static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template>& templates, const Template& sorted)
{
    int idx = templates.IndexOf((void*)&sorted);
    if (idx == -1) {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}
}

// FUNCTION: 0x0056F010
int Gff4::FlatFile::AddSortedTemplate(const Template* def)
{
    return AddUniqueTemplate(templates, MakeSortedStruct(*def));
}
