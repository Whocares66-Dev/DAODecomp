// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; reference at +0x89 differs only by name. NAME: 0x0067BA40 std::_Tree_const_iterator::operator-- cannot be right because VC8 xtree defines operator-- inline calling const_iterator::_Dec, which is the emitted function at this address. Also mapped list size needs further investigation: real VC8 list produces nil offset 0x21 while original has 0x25.
#include <map>
#include <list>
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
struct ListValue { int pad[4]; };
namespace InputMapper {
 inline bool operator<(const KeyWord& left, const KeyWord& right) {
  int result = left.operator<(&right.word);
  return *reinterpret_cast<const bool*>(&result);
 }
}
// Inserts a key and list into the input mapping tree if the key is absent.
// FUNCTION: 0x0087CEC0 std::_Tree::insert
template class std::map<InputMapper::KeyWord, ListValue >;




