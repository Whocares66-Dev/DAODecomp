#include <algorithm>
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)

namespace Gff4 {
class File { public: Template MakeSortedStruct(Template def); };
}
// FUNCTION: 0x00A2B720
Gff4::Template Gff4::File::MakeSortedStruct(Template def) {
    std::sort(def.fields.begin(), def.fields.end(), (bool (*)(const Field&, const Field&))Field::LabelLess);
    if (!def.unkC) def.unkC = 1;
    return def;
}
