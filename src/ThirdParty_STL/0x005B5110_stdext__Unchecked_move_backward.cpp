#include <vector>
#include <string>
#include <utility>
typedef std::pair<std::wstring, std::wstring> Pair;
// FUNCTION: 0x005B5110 stdext::_Unchecked_move_backward
Pair* (*g_move)(Pair*, Pair*, Pair*) = &stdext::_Unchecked_move_backward<Pair*, Pair*>;
