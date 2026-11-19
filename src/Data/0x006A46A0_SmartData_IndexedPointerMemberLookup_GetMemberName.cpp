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
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
