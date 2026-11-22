#include <map>
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
struct ListValue { int pad[4]; };
namespace std {
 template<> struct less<InputMapper::KeyWord> : binary_function<InputMapper::KeyWord, InputMapper::KeyWord, bool> {
 __forceinline bool operator()(const InputMapper::KeyWord& left, const InputMapper::KeyWord& right) const {
  return static_cast<unsigned char>(left.operator<(&right.word)) != 0;
 }
 };
}
// Inserts an input mapping using a position hint.
// FUNCTION: 0x0087D090 std::_Tree::insert
template class std::map<InputMapper::KeyWord, ListValue>;
