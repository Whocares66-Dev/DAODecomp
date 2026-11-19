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

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x00631BB0
void* SmartData::IndexedPointerMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
