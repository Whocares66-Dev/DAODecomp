#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "CSAreaList.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x006FBE10 std::vector<CSAreaList::Entry>::resize
template<> void std::vector<CSAreaList::Entry>::resize(unsigned count) {
    resize(count, CSAreaList::Entry());
}
