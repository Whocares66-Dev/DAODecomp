#include "Gff4/Template.h"
#include <string.h>

// out of line in the exe
template<> void std::vector<Gff4::Template>::push_back(const Gff4::Template& value);


namespace Gff4 {
class File {
public:
    File();
    struct {
        int m0, m1, m2, m3, m4, m5, m6;
    } head;
    ECBase::ECDynArray<Template> templates;
};
}

// FUNCTION: 0x004DEE40
Gff4::File::File() : head(), templates(0)
{
    head.m0 = 0x20464647;
    head.m1 = 0x302e3456;
    head.m2 = 0x20204350;
    Gff4::Template value;
    value.unkC = -1;
    templates.push_back(value);
}

