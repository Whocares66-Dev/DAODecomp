#include <vector>
class ResRef { public: int data[9]; ResRef(); };
class CSAreaList { public: struct Entry { int unk0; ResRef resRef; int unk28[8]; Entry() : unk0(-1) {} }; };
// FUNCTION: 0x006FBE10 std::vector<CSAreaList::Entry>::resize
template class std::vector<CSAreaList::Entry>;
