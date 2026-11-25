#include "Input.h"

// out of line in the exe (0x00698C30)
namespace std { template<> void list<unsigned int>::push_back(const unsigned int&); }

// FUNCTION: 0x00892210
int Input::AppendBinding(int* key, int* input)
{
    bindings.push_back((const Binding&)InputBinding(*key));
    int count = bindings.InlineSize();
    key = (int*)(count + -1);
    map[*input].push_back(*(unsigned int*)&key);
    return bindings.InlineSize() + -1;
}
