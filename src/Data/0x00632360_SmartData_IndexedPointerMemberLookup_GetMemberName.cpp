#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class String {
public:
    void IntToWide(unsigned int value);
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
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
