#include <string.h>
#define private public
#define protected public
#include "Gff4/Template.h"
#undef protected
#undef private
#define vector rooted_vector
#include "Gff4/RootedFile.h"
#undef vector
namespace std { template<> void vector<int*>::_Tidy() throw(); }



class CCCreatureStats {
public:
    static void DefineCPS1Schema(void* templateDef, void* file);
    static unsigned int BuildCPS1Template(void* file);
};

// FUNCTION: 0x0062D6D0
unsigned int CCCreatureStats::BuildCPS1Template(void* file) {
    Gff4::Template t(0x31535043);
    CCCreatureStats::DefineCPS1Schema(&t, file);
    return ((Gff4::RootedFile*)file)->AddTemplate(&t);
}
