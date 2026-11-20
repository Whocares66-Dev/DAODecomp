#include <windows.h>
#include <vector>

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    char pad0[8];
    std::vector<void*> nodes8;
    bool SetAttribute(void* element, void* name, void* value);
    void SetDistanceLimits(float a, float b);
};
}

int swprintf(wchar_t* buffer, const wchar_t* format, ...);

// FUNCTION: 0x005AE230
void GraphicsStructures::PHYToXMLBuilder::SetDistanceLimits(float a, float b)
{
    static wchar_t* s_MinDistance = (wchar_t*)L"MinDistance";
    static wchar_t* s_MaxDistance = (wchar_t*)L"MaxDistance";
    wchar_t buf[256];
    swprintf(buf, L"%f", (double)b);
    SetAttribute(*nodes8.rbegin(), s_MaxDistance, buf);
    swprintf(buf, L"%f", (double)a);
    SetAttribute(*nodes8.rbegin(), s_MinDistance, buf);
}
