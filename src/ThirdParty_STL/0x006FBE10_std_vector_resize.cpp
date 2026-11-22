#include <vector>
#include "ResRef.h"  // verified class header (tools/adopt.py)
class CSAreaList { public: struct Entry { int unk0; ResRef resRef; Entry() : unk0(-1) {} }; };
// FUNCTION: 0x006FBE10 std::vector<CSAreaList::Entry>::resize
template class std::vector<CSAreaList::Entry>;
