#include "CVirtualMachine.h"

// FUNCTION: 0x00A2F460
int CVirtualMachine::StackPopVector(float* v)
{
    float value;
    int ok = StackPopFloat(&value);
    if (ok == 1) {
        v[2] = value;
        ok = StackPopFloat(&value);
        if (ok == 1) {
            v[1] = value;
            ok = StackPopFloat(&value);
            if (ok == 1) {
                v[0] = value;
            }
        }
    }
    return ok;
}
