#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include <windows.h>
#include "GUI/ScaleformTokenObserver.h"

namespace Core {
struct Map {
    void** MapFindValue(const unsigned int& key);
};
}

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
        void** p = ((Core::Map*)&observersById)->MapFindValue(id);
        GUI::ScaleformTokenObserver* o = (GUI::ScaleformTokenObserver*)*p;
        if (o != 0) {
            o->text = *tp;
            o->Refresh();
        }
    }
    return arg;
}
