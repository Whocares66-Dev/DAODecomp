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

class Equipment;

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};

template<> class IndexedPointerMemberLookup<Equipment> {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

// FUNCTION: 0x006A46A0
void* SmartData::IndexedPointerMemberLookup<Equipment>::GetMemberName(void* container, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
