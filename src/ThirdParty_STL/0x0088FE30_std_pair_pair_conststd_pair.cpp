#include <utility>
#include <new>
#include "InputModeGroup.h"
typedef std::pair<const std::wstring, InputModeGroup> InputPair;
// FUNCTION: 0x0088FE30 std::pair<std::wstring const,InputModeGroup>::pair
void make_pair_copy(void* p, const InputPair& source) { new (p) InputPair(source); }

