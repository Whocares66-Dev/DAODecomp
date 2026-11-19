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
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
