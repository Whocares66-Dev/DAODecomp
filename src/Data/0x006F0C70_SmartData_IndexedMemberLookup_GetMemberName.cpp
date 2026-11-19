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
    void IntToWide(int value);
};

namespace SmartData {
class IndexedMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006F0C70
void* __stdcall SmartData::IndexedMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
