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

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

// FUNCTION: 0x007AE9D0
void* SmartData::IndexedPointerMemberLookup::GetMemberName(void* container, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
