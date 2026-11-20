#pragma inline_depth(6)
#include <map>
#include <list>
namespace CutscenePlayer { struct ActorDependencyList { std::list<int> entries; int a; }; }
// FUNCTION: 0x007D6E00 std::_Tree::_Erase
template class std::map<unsigned int, CutscenePlayer::ActorDependencyList>;
