#include "Input.h"

// FUNCTION: 0x008937F0
void __stdcall Input::AddBindingPair(int* key1, int* key2, int* input)
{
    Get()->AppendBindingPair(key1, key2, input);
}
