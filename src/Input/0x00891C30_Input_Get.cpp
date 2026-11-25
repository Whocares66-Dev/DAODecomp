#include "Input.h"

Input* g_input;

// FUNCTION: 0x00891C30
Input* Input::Get()
{
    if (g_input == 0) {
        g_input = new Input();
    }
    return g_input;
}
