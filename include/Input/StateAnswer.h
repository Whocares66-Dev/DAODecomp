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
        struct
        {
            int value;
            int tag;
        };
        int pad[2];
    };
};
