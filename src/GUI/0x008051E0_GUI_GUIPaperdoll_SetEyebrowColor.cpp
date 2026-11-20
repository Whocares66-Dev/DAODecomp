#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& o);
};
}

namespace ECBase {
typedef std::wstring ECString;
template<class T> class ECDynArray {
public:
    static ECString s_default;
};
}

namespace GUI {
namespace CharGenMorphConfig {
void* __cdecl Get();
}

// keeps its own GUIPaperdoll: C2371 'ECBase::ECString' : redefinition; different basic types
class GUIPaperdoll {
public:
    void QueueMorphUpdate();
    void SetEyebrowColor(float value);
    char pad0[0x1e4];
    int* field_0x1E4;
    char pad1[0x294 - 0x1e8];
    float field_0x294;
};
}

// FUNCTION: 0x008051E0
void GUI::GUIPaperdoll::SetEyebrowColor(float value)
{
    field_0x294 = value;
    char* cfg = (char*)GUI::CharGenMorphConfig::Get();
    std::wstring* a;
    unsigned idx = (unsigned)field_0x294;
    if (*(int*)(cfg + 0x1f4) != 0 && idx < (unsigned)((*(int*)(cfg + 0x1f8) - *(int*)(cfg + 0x1f4)) / 28))
    {
        unsigned t = idx * 7;
        a = (std::wstring*)(*(volatile int*)(cfg + 0x1f4) + t * 4);
    }
    else
        a = (std::wstring*)&ECBase::ECDynArray<ECBase::ECString>::s_default;
    int* arr = field_0x1E4 + 4;
    std::wstring* b;
    if (arr[1] != 0 && (unsigned)((arr[2] - arr[1]) / 28) > 10)
        b = (std::wstring*)(((volatile int*)arr)[1] + 0x118);
    else
        b = (std::wstring*)&ECBase::ECDynArray<ECBase::ECString>::s_default;
    b->operator=(*a);
    QueueMorphUpdate();
}
