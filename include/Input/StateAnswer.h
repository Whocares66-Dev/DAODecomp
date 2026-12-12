#pragma once
#include "Input.h"

class Input::StateAnswer
{
  public:
    StateAnswer();
    int AsInt();
    bool AsBool();
    float AsFloat();
    void SetBool(bool value);
    void SetInt(int value);
    union {
        int value;
        bool boolValue;
        float floatValue;
    };
    int tag;
};
