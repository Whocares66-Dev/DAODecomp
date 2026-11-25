#include <vector>
#include <windows.h>
#include "GUI/ScaleformTokenObserver.h"

// FUNCTION: 0x0051A3C0
unsigned int GuiMovie::AddTokenObserver(ECBase::ECString* label, ECBase::ECString* tokenPath, ECBase::ECString* extra) {
    ECBase::ECString* lbl = label;
    unsigned int result;
    if (HasTokenObserver(lbl)) {
        void** p = observersByLabel.FindOrDefault(*label);
        GUI::ScaleformTokenObserver* o = (GUI::ScaleformTokenObserver*)*p;
        result = o->id;
        o->Rebind(*extra);
    } else {
        unsigned int id = --nextObserverId;
        result = id;
        unsigned int key = id;
        GUI::ScaleformTokenObserver* obs = new GUI::ScaleformTokenObserver(this, lbl, id, tokenPath, extra, 0.0f);
        observersByLabel.map[*lbl] = obs;
        observersById.entries[key] = obs;
        ((SmartData::TokenStringObserver*)obs)->Refresh();
    }
    return result;
}
