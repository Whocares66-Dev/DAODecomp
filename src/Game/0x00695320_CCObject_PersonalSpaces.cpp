#include "CCObject.h"

// FUNCTION: 0x00695320
float CCObject::PersonalSpaces(int* param_1, int* param_2)
{
    float local = 0.0f;
    if (param_1 != 0) {
        local = (float)(((CCObject*)param_1)->PersonalSpace() + 0.0);
    }
    if (param_2 != 0) {
        local = ((CCObject*)param_2)->PersonalSpace() + local;
    }
    return local;
}