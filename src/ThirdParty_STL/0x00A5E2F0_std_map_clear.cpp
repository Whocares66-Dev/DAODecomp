// Keep the VC8 typedef separate from the verified header's std::wstring class.
#define wstring VC8WString
#include <map>
#include <string>
#undef wstring
#include "AnimBase/ClipEventsEntry.h"  // verified class header (tools/adopt.py)
typedef std::_Tree<std::_Tmap_traits<int,AnimBase::ClipEventsEntry*,std::less<int>,std::allocator<std::pair<const int,AnimBase::ClipEventsEntry*> >,false> > ClipTree;
template<> void ClipTree::_Erase(_Nodeptr);
namespace std {
template<> class map<wstring,AnimBase::ClipEventsEntry*> : public ClipTree {
public:
 void clear();
};
}
// FUNCTION: 0x00A5E2F0
void std::map<std::wstring,AnimBase::ClipEventsEntry*>::clear() {
 for (iterator it = begin(); it != end(); ++it) {
  delete it->second;
 }
 ClipTree::clear();
}


