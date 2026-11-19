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

class PartyPickerEntry;

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* items;
};
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template<> class IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> > {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x00632360
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> >::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
