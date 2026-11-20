#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
struct AddInItem { std::vector<int> v; int d[112]; AddInItem& operator=(const AddInItem& o) { v=o.v; for(int i=0;i<112;++i)d[i]=o.d[i]; return *this; } };
namespace std { template<class I, class O> inline O _Copy(I first, I last, O dest) { _Copy_opt(first,last,dest,random_access_iterator_tag(),_Nonscalar_ptr_iterator_tag(),_Range_checked_iterator_tag()); return dest+(last-first); } }
// FUNCTION: 0x0049D570 std::_Copy<AddInItem*,AddInItem*>
template AddInItem* std::_Copy<AddInItem*,AddInItem*>(AddInItem*,AddInItem*,AddInItem*);
