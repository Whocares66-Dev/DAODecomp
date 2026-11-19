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

namespace CutscenePlayer { struct ActorDependencyList { virtual void vf() {} int d[1]; ActorDependencyList() {} ActorDependencyList(const ActorDependencyList& o) { d[0] = o.d[0]; } ActorDependencyList& operator=(const ActorDependencyList& o) { d[0] = o.d[0]; return *this; } ~ActorDependencyList() {} bool operator==(const ActorDependencyList& o) const { return d[0] == o.d[0]; } bool operator<(const ActorDependencyList& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x007DECF0 std::_Tree<std::_Tmap_traits<unsigned int,CutscenePlayer::ActorDependencyList>>::_Tidy
template class std::map<unsigned int,CutscenePlayer::ActorDependencyList >; template class std::_Tree<std::_Tmap_traits<unsigned int,CutscenePlayer::ActorDependencyList,std::less<unsigned int >,std::allocator<std::pair<const unsigned int,CutscenePlayer::ActorDependencyList > >,false > >;
