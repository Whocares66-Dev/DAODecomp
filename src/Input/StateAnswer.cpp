#include "PCH/CorePCH.h"
#include "Input/StateAnswer.h"

// FUNCTION: 0x008973E0
Input::StateAnswer::StateAnswer()
{
    tag = 3;
}

// FUNCTION: 0x008973F0
bool Input::StateAnswer::AsBool()
{
    if (tag == 3)
    {
        return false;
    }
    return boolValue;
}

// FUNCTION: 0x00897400
int Input::StateAnswer::AsInt()
{
    if (tag == 3)
    {
        return 0;
    }
    return value;
}

// FUNCTION: 0x00897410
float Input::StateAnswer::AsFloat()
{
    if (tag == 3)
    {
        return 0.0f;
    }
    return floatValue;
}

// FUNCTION: 0x00897420
void Input::StateAnswer::SetBool(bool value)
{
    tag = 0;
    boolValue = value;
}

// FUNCTION: 0x00897430
void Input::StateAnswer::SetInt(int value)
{
    tag = 1;
    this->value = value;
}
