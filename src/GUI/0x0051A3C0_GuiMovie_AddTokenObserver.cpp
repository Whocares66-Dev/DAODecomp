#include <windows.h>

namespace std {
template<class K, class V> class map {
public:
    V& operator[](const K* key);
};
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V& operator[](const K* key);
};
}

template<class K, class V> class StringMap {
public:
    V FindOrDefault(const K* key);
};

class GuiMovie;

namespace GUI {
class ScaleformTokenObserver {
public:
    void* vf0;
    int pad0[(0x9c - 4) / 4];
    unsigned int unk9C;
    ScaleformTokenObserver(GuiMovie* movieArg, std::wstring* labelArg, unsigned int idArg, std::wstring* tokenPath, std::wstring* extra, float delay);
    void Rebind(const std::wstring& label);
};
}

namespace SmartData {
class TokenStringObserver {
public:
    void Refresh();
};
}

class GuiMovie {
public:
    char pad0[0x3c];
    stdext::hash_map<std::wstring, void*> objects;
    char pad1[0x84 - 0x3c - sizeof(stdext::hash_map<std::wstring, void*>)];
    std::map<unsigned int, void*> observersById;
    char pad2[0x98 - 0x84 - sizeof(std::map<unsigned int, void*>)];
    unsigned int nextObserverId;
    bool HasTokenObserver(std::wstring* label);
    unsigned int AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra);
};

// FUNCTION: 0x0051A3C0
unsigned int GuiMovie::AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra) {
    std::wstring* lbl = label;
    unsigned int result;
    if (HasTokenObserver(lbl)) {
        void** p = (void**)((StringMap<std::wstring, void*>*)&objects)->FindOrDefault(label);
        GUI::ScaleformTokenObserver* o = (GUI::ScaleformTokenObserver*)*p;
        result = o->unk9C;
        o->Rebind(*extra);
    } else {
        unsigned int id = --nextObserverId;
        result = id;
        unsigned int key = id;
        GUI::ScaleformTokenObserver* obs = new GUI::ScaleformTokenObserver(this, lbl, id, tokenPath, extra, 0.0f);
        *(void**)&objects[lbl] = obs;
        observersById[&key] = obs;
        ((SmartData::TokenStringObserver*)obs)->Refresh();
    }
    return result;
}
