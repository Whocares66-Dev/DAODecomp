#include <map>
#include <list>
class CutscenePlayer { public: struct ActorDependencyList { std::list<int> items; int unkC; }; };
// FUNCTION: 0x007D7280 std::_Tree<std::_Tmap_traits<unsigned int,CutscenePlayer::ActorDependencyList>>::erase
template class std::_Tree<std::_Tmap_traits<unsigned int,CutscenePlayer::ActorDependencyList,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,CutscenePlayer::ActorDependencyList> >,false> >;

