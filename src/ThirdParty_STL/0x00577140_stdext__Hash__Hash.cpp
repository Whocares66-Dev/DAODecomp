// Keep VC8's unused wide-string typedef separate from the verified declaration.
#define wstring VC8_wstring
#include <hash_map>
#include <utility>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)
struct Elem12 { int unk0, unk4, unk8; };
typedef stdext::hash_map<int,int> Hash;
typedef std::pair<Hash, std::pair<Elem12, std::vector<Resources> > > Layout;
// FUNCTION: 0x00577140 std::pair::~pair
void Destroy(Layout* p) { p->~Layout(); }
