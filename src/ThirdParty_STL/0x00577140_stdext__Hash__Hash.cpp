#include <hash_map>
#include <utility>
class Resources { public: int unk0; ~Resources(); };
struct Elem12 { int unk0, unk4, unk8; };
typedef stdext::hash_map<int,int> Hash;
typedef std::pair<Hash, std::pair<Elem12, std::vector<Resources> > > Layout;
// FUNCTION: 0x00577140 std::pair::~pair
void Destroy(Layout* p) { p->~Layout(); }
