#include "../../include/Renderer/SQObject.h"

void __cdecl _invalid_parameter_noinfo();

// From src/Rendering/0x0046C790_Renderer_SQObject_GetClasses.cpp
// FUNCTION: 0x0046C790
void Renderer::SQObject::GetClasses(unsigned int* count, void*** data)
{
    unsigned int n;
    if (first == 0)
        n = 0;
    else
        n = ((int)last - (int)first) >> 2;
    *count = n;
    if (n > 0) {
        void** p = first;
        int d = 0;
        if (p != 0)
            d = ((int)last - (int)p) >> 2;
        if (p == 0 || d == 0) {
            p = 0;
        } else {
            if (p > last)
                _invalid_parameter_noinfo();
            if (p >= last)
                _invalid_parameter_noinfo();
        }
        *data = p;
    }
}
