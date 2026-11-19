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

class Alert;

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

// FUNCTION: 0x00628840
template<class T>
void* SmartData::IndexedPointerMemberLookup<T>::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}

void* Instantiate_0x00628840(void* a, unsigned int i)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert*> > lookup;
    return lookup.GetMemberName(a, i);
}
