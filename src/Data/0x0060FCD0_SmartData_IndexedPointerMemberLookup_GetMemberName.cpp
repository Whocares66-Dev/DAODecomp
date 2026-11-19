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

namespace GUI {
class HighlightInfo;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* data;
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0060FCD0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo*> >::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
