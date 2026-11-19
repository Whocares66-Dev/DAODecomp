#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_IntToString(unsigned int value);
};

namespace ECBase {
template<class T> class ECDynArray;
}

namespace GUI {
namespace GUICommunityFeatures {
struct tagFilterData;
}
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x00624BA0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
