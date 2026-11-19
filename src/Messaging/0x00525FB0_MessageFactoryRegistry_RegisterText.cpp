#include <windows.h>

namespace std {
struct wstring {
    int unk0;
    union { const wchar_t* ptr; int inl[4]; } data;
    int length;
    unsigned int capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
struct PrintToLogMessage {
    static void CreateDefault();
};
}

namespace Messages {
struct MessageFactoryEntry {
    void* createFn;
    std::wstring name;
    int unk20;
    __forceinline MessageFactoryEntry(void* fn, const std::wstring& n) : createFn(fn), name(n), unk20(0) {}
    ~MessageFactoryEntry();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class MessageFactoryRegistry {
public:
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x00525FB0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    int length = name.length;
    void* data;
    if (name.capacity >= 8)
        data = (void*)name.data.ptr;
    else
        data = (void*)name.data.inl;
    unsigned int key = Crc32Wide(data, length);
    Messages::MessageFactoryEntry tmp((void*)&T::CreateDefault, name);
    Messages::MessageFactoryEntry* e = entries.operator[](&key);
    e->createFn = tmp.createFn;
    e->name = tmp.name;
    e->unk20 = tmp.unk20;
}

template void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const std::wstring& name);
