#include "Input.h"

// out of line in the exe (0x00698C30)
namespace std { template<> void list<unsigned int>::push_back(const unsigned int&); }

// FUNCTION: 0x008922A0
int Input::AppendBindingPair(int* key1, int* key2, int* input)
{
    bindings.push_back((const Binding&)InputBinding(*key1, *key2));
    key2 = (int*)(bindings.InlineSize() - 1);
    map[*input].push_back(*(unsigned int*)&key2);
    return bindings.InlineSize() - 1;
}
