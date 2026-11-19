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
template<class T> class ECDynArray {
public:
    int unk0;
};
}

class Tutorial;

namespace SmartData {
template<class K> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006937A0
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial*> >::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
