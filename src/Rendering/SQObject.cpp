#include "Renderer/SQObject.h"

void __cdecl _invalid_parameter_noinfo();

// From src/Rendering/0x0046C790_Renderer_SQObject_GetClasses.cpp
// FUNCTION: 0x0046C790
void Renderer::SQObject::GetClasses(unsigned int *count, void ***data)
{
    unsigned int n;
    if ((*(void ***)((char *)this + 0x14)) == 0)
        n = 0;
    else
        n = ((int)(*(void ***)((char *)this + 0x18)) - (int)(*(void ***)((char *)this + 0x14))) >> 2;
    *count = n;
    if (n > 0)
    {
        void **p = (*(void ***)((char *)this + 0x14));
        int d = 0;
        if (p != 0)
            d = ((int)(*(void ***)((char *)this + 0x18)) - (int)p) >> 2;
        if (p == 0 || d == 0)
        {
            p = 0;
        }
        else
        {
            if (p > (*(void ***)((char *)this + 0x18)))
                _invalid_parameter_noinfo();
            if (p >= (*(void ***)((char *)this + 0x18)))
                _invalid_parameter_noinfo();
        }
        *data = p;
    }
}
