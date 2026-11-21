// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero byte differences; reference at +0x81 only. NAME: 0x00880CD0 std::map<int,InputMapper::KeyRecord>::iterator::operator-- cannot be right because the VC8 STL instantiation emits a call to std::_Tree<...>::const_iterator::_Dec there; operator-- itself is inlined. Real VC8 map and a 40-byte KeyRecord exactly match all instructions.
#include <map>
namespace InputMapper { struct KeyRecord { int data[10]; }; }
// FUNCTION: 0x008819E0 std::_Tree<std::_Tmap_traits<int,InputMapper::KeyRecord>>::insert
template class std::map<int,InputMapper::KeyRecord>; template class std::_Tree<std::_Tmap_traits<int,InputMapper::KeyRecord,std::less<int>,std::allocator<std::pair<const int,InputMapper::KeyRecord> >,false> >;
