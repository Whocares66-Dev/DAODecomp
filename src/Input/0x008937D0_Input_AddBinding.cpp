#include "Input.h"

// FUNCTION: 0x008937D0
void __stdcall Input::AddBinding(int* key, int* input)
{
    Get()->AppendBinding(key, input);
}
