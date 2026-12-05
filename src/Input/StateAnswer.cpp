#include "PCH/CorePCH.h"
#include "Input/StateAnswer.h"

// From src/ThirdParty_LogitechLCD/0x008973E0_Input_StateAnswer_StateAnswer.cpp
// FUNCTION: 0x008973E0
Input::StateAnswer::StateAnswer()
{
    pad[1] = 3;
}

// From src/ThirdParty_LogitechLCD/0x008973F0_Input_StateAnswer_AsBool.cpp
// FUNCTION: 0x008973F0
bool Input::StateAnswer::AsBool()
{
    if (tag == 3)
    {
        return false;
    }
    return *(bool *)&value;
}

// From src/ThirdParty_LogitechLCD/0x00897400_Input_StateAnswer_AsInt.cpp
// FUNCTION: 0x00897400
int Input::StateAnswer::AsInt()
{
    if (pad[1] == 3)
    {
        return 0;
    }
    return pad[0];
}

// From src/ThirdParty_LogitechLCD/0x00897410_Input_StateAnswer_AsFloat.cpp
// FUNCTION: 0x00897410
float Input::StateAnswer::AsFloat()
{
    if (tag == 3)
    {
        return 0.0f;
    }
    return *(float *)&value;
}

// From src/ThirdParty_LogitechLCD/0x00897420_Input_StateAnswer_SetBool.cpp
// FUNCTION: 0x00897420
void Input::StateAnswer::SetBool(bool value)
{
    pad[1] = 0;
    *(bool *)this = value;
}

// From src/ThirdParty_LogitechLCD/0x00897430_Input_StateAnswer_SetInt.cpp
// FUNCTION: 0x00897430
void Input::StateAnswer::SetInt(int value)
{
    this->tag = 1;
    this->value = value;
}
