#include <windows.h>

namespace std {
struct wstring {
    int pad0[2];
    wchar_t buf[8];
    int pad1;
    wstring();
    ~wstring();
};
}

namespace Items {
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, std::wstring* modelName, std::wstring* iconName);

// FUNCTION: 0x00A667D0
std::wstring __cdecl GetVariationModelName(int baseItem, int variation) {
    std::wstring modelName;
    std::wstring iconName;
    GetVariationNames((unsigned short)baseItem, (unsigned char)variation, &modelName, &iconName);
    return modelName;
}
}
