#include <windows.h>
#include <map>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

#include "GuiMovieEntry.h"

class DefaultSet {
public:
    std::map<unsigned int, Math::VectorUA4f> tree;
    GuiMovieEntry* entry;
    ~DefaultSet();
};

// FUNCTION: 0x0052A980
DefaultSet::~DefaultSet()
{
    delete entry;
}
