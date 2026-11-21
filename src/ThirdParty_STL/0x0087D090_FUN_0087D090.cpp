#include <map>
struct ListValue { int pad[4]; };
class InputMapper {
public:
 struct KeyWord {
  unsigned int word, state;
  bool operator<(const unsigned int*) const;
  bool operator<(const KeyWord& other) const { return operator<(&other.word); }
 };
};
// Inserts an input mapping using a position hint.
// FUNCTION: 0x0087D090 std::_Tree::insert
template class std::map<InputMapper::KeyWord, ListValue>;
