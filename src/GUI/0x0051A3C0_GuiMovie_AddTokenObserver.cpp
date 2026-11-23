#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include <windows.h>
#include "GUI/ScaleformTokenObserver.h"

template<class K, class V> class StringMap {
public:
    V FindOrDefault(const K* key);
};

// FUNCTION: 0x0051A3C0
unsigned int GuiMovie::AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra) {
    std::wstring* lbl = label;
    unsigned int result;
    if (HasTokenObserver(lbl)) {
        void** p = (void**)((StringMap<std::wstring, void*>*)&objects)->FindOrDefault(label);
        GUI::ScaleformTokenObserver* o = (GUI::ScaleformTokenObserver*)*p;
        result = o->id;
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
