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

class Inventory;

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};
}

// FUNCTION: 0x006A4770
template<class T>
void* SmartData::IndexedPointerMemberLookup<T>::GetMemberName(void* container, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}

void* f_instantiate_6A4770(SmartData::IndexedPointerMemberLookup<Inventory>* p, void* c, unsigned int i)
{
    return p->GetMemberName(c, i);
}
