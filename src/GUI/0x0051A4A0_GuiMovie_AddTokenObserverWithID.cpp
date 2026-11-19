#include <windows.h>

namespace std {
template<class K, class V> class map {
public:
    V& operator[](const K* key);
};
class wstring {
public:
    char pad[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
    wstring* append(const void* arg);
    void operator=(const wstring& s);
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K* key);
};
}

class Core {
public:
    void** MapFindValue(const unsigned int* key);
};

class GuiMovie;

namespace SmartData {
class TokenStringObserver {
public:
    char pad0[0x14];
    std::wstring label;
    void Refresh();
};
}

namespace GUI {
class ScaleformTokenObserver : public SmartData::TokenStringObserver {
public:
    char pad1[0xa0 - 0x30];
    ScaleformTokenObserver(GuiMovie* movieArg, std::wstring* labelArg, unsigned int idArg, std::wstring* tokenPath, std::wstring* extra, float delay);
};
}

void* operator_new(unsigned int size);

class GuiMovie {
public:
    char pad0[0x3c];
    stdext::hash_map<std::wstring, void*> objects;
    char pad1[0x84 - 0x3c - sizeof(stdext::hash_map<std::wstring, void*>)];
    std::map<unsigned int, void*> observersById;
    char pad2[0x98 - 0x84 - sizeof(std::map<unsigned int, void*>)];
    unsigned int nextObserverId;
    bool HasTokenObserverWithID(unsigned int id);
    unsigned int AddTokenObserverWithID(unsigned int id, std::wstring* tokenPath, float delay);
};

// FUNCTION: 0x0051A4A0
unsigned int GuiMovie::AddTokenObserverWithID(unsigned int id, std::wstring* tokenPath, float delay) {
    std::wstring* tp = tokenPath;
    unsigned int arg = id;
    if (!HasTokenObserverWithID(arg)) {
        std::wstring label(L"_cb");
        label.append((const void*)arg);
        GUI::ScaleformTokenObserver* obj = new GUI::ScaleformTokenObserver(this, &label, arg, tp, &label, delay);
        *(void**)&objects[&label] = obj;
        observersById[&id] = obj;
        ((SmartData::TokenStringObserver*)obj)->Refresh();
    } else {
        void** p = ((Core*)&observersById)->MapFindValue(&id);
        GUI::ScaleformTokenObserver* o = (GUI::ScaleformTokenObserver*)*p;
        if (o != 0) {
            o->label = *tp;
            o->Refresh();
        }
    }
    return arg;
}
