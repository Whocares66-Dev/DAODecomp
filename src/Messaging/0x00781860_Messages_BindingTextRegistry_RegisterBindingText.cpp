#include <windows.h>

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int length;
    unsigned int capacity;
    wstring(const wstring& other);
    wstring& operator=(const wstring& other);
    ~wstring();
};

template<class K, class V>
class map {
public:
    V& operator[](const K& key);
    template<class T> void RegisterBindingText(const std::wstring& name);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
class CenterOnObjectUnderCursorMessage {
public:
    static void Create();
};

class SharedMapEntry {
public:
    void (*unk0)();
    std::wstring name;
    int unk20;
};
}

namespace Messages {

class MessageFactoryEntry {
public:
    void (*unk0)();
    std::wstring name;
    int unk1C;
    MessageFactoryEntry(void (*f)(), const std::wstring& n) : unk0(f), name(n) {
        unk1C = 0;
    }
    ~MessageFactoryEntry();
};

}

// FUNCTION: 0x00781860
template<class K, class V> template<class T>
void std::map<K, V>::RegisterBindingText(const std::wstring& name)
{
    int length = name.length;
    unsigned int key = Crc32Wide(name.capacity >= 8 ? (void*)name.ptr : (void*)name.buf, length);
    Messages::MessageFactoryEntry tmp(T::Create, name);
    V& dst = (*this)[key];
    dst.unk0 = tmp.unk0;
    dst.name = tmp.name;
    dst.unk20 = tmp.unk1C;
}

template void std::map<unsigned int, GUI::SharedMapEntry>::RegisterBindingText<GUI::CenterOnObjectUnderCursorMessage>(const std::wstring& name);
