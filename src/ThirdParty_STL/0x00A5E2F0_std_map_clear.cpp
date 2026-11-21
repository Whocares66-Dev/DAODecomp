#include <map>
#include <string>
namespace AnimBase { class ClipEventsEntry { public: ~ClipEventsEntry(); }; }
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


