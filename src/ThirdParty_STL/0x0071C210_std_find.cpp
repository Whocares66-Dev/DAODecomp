#include <list>
#include <algorithm>
namespace ECBase { struct ECList { struct iterator : public std::list<void*>::iterator {}; }; }
// FUNCTION: 0x0071C210 std::find<ECBase::ECList::iterator,void *>
template ECBase::ECList::iterator std::find(ECBase::ECList::iterator, ECBase::ECList::iterator, void* const&);
