#include "Renderer/SQObject.h"

void __cdecl _invalid_parameter_noinfo();

struct SQObjectClassesAccess : std::vector<void *>
{
    using std::vector<void *>::_Myfirst;
    using std::vector<void *>::_Mylast;
};

// From src/Rendering/0x0046C790_Renderer_SQObject_GetClasses.cpp
// FUNCTION: 0x0046C790
void Renderer::SQObject::GetClasses(unsigned int *count, void ***data)
{
    SQObjectClassesAccess &v = static_cast<SQObjectClassesAccess &>(classes);
    unsigned int n;
    if (v._Myfirst == 0)
        n = 0;
    else
        n = ((int)v._Mylast - (int)v._Myfirst) >> 2;
    *count = n;
    if (n > 0)
    {
        void **p = v._Myfirst;
        int d = 0;
        if (p != 0)
            d = ((int)v._Mylast - (int)p) >> 2;
        if (p == 0 || d == 0)
        {
            p = 0;
        }
        else
        {
            if (p > v._Mylast)
                _invalid_parameter_noinfo();
            if (p >= v._Mylast)
                _invalid_parameter_noinfo();
        }
        *data = p;
    }
}
