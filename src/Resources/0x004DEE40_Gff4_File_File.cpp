#include "Gff4/Template.h"
#include <string.h>
#include "Gff4/File.h"

// out of line in the exe
template<> void std::vector<Gff4::Template>::push_back(const Gff4::Template& value);


namespace Gff4 {

}

// FUNCTION: 0x004DEE40
Gff4::File::File() : head(), templates(0)
{
    head.magic = 0x20464647;
    head.version = 0x302e3456;
    head.platform = 0x20204350;
    Gff4::Template value;
    value.unkC = -1;
    templates.push_back(value);
}

