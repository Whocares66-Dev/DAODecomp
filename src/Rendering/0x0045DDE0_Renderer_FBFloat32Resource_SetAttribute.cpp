#include <math.h>

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
double __cdecl __wtof(const wchar_t* s);
int __cdecl swscanf(const wchar_t* buffer, const wchar_t* format, ...);

namespace Renderer {
class FBFloat32Resource {
public:
    int pad0[2];
    int exposeMode;      // +0x08
    int pad1[7];         // +0x0C..+0x27
    bool dirty;          // +0x28
    bool exposed;        // +0x29
    bool animatable;     // +0x2A
    char pad2;           // +0x2B
    float value;         // +0x2C
    float rangeMin;      // +0x30
    float rangeMax;      // +0x34
    void SetAttribute(wchar_t* name, wchar_t* value);
};
}

// FUNCTION: 0x0045DDE0
void Renderer::FBFloat32Resource::SetAttribute(wchar_t* name, wchar_t* value)
{
    wchar_t* nm = name;
    if (_wcsicmp(nm, L"value") == 0) {
        float v = (float)__wtof(value);
        this->value = v;
        float d = rangeMin - rangeMax;
        if (fabsf(d) > 9.999999974752427e-07f) {
            float c;
            if (v <= rangeMin) c = rangeMin;
            else if (rangeMax <= v) c = rangeMax;
            else c = v;
            dirty = true;
            this->value = c;
        } else {
            dirty = true;
        }
        return;
    }
    int ret = _wcsicmp(name, L"expose");
    if (ret == 0) {
        bool b = false;
        int mode = ret + 2;
        if (_wcsicmp(value, L"true") == 0) {
            b = true;
        } else if (_wcsicmp(value, L"numeric") == 0) {
            b = true;
            mode = 0;
        } else if (_wcsicmp(value, L"slider") == 0) {
            b = true;
            mode = 1;
        }
        exposed = b;
        exposeMode = mode;
        return;
    }
    if (_wcsicmp(name, L"animatable") == 0) {
        bool b = false;
        if (_wcsicmp(value, L"true") == 0) b = true;
        animatable = b;
        return;
    }
    if (_wcsicmp(name, L"range") == 0) {
        swscanf(value, L"%f %f", &rangeMin, &rangeMax);
    }
}

