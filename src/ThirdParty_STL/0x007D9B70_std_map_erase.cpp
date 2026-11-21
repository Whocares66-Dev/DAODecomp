// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, all 201 original bytes match; reference at +0x99 names VC8 std::_Tree<...>::const_iterator::_Inc, but checker expects std::_Tree_const_iterator::operator++. NAME: 0x00527960 std::_Tree_const_iterator::operator++ cannot be right for this compilation because the actual VC8 map header calls its const_iterator::_Inc helper, also proven by src/ThirdParty_STL/0x00527960_std__Tree_const_iterator_operator.cpp.
#include <map>
class CutscenePlayer { public: struct ActorDependencyList { int unk0; }; };
// FUNCTION: 0x007D9B70 std::_Tree<std::_Tmap_traits<unsigned int,CutscenePlayer::ActorDependencyList>>::erase
template class std::map<unsigned int,CutscenePlayer::ActorDependencyList>; template class std::_Tree<std::_Tmap_traits<unsigned int,CutscenePlayer::ActorDependencyList,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,CutscenePlayer::ActorDependencyList> >,false> >;
