#include "GuiMovie.h"
#include "GUI/ScaleformTokenObserver.h"
#include <vector>
#include <windows.h>

// From src/GUI/0x005184D0_GuiMovie_IsShown.cpp
// FUNCTION: 0x005184D0
bool GuiMovie::IsShown() const {
    return state == 2;
}

// From src/GUI/0x005184E0_GuiMovie_SetTimeScale.cpp
// FUNCTION: 0x005184E0
void GuiMovie::SetTimeScale(float scale) {
    timeScale = scale;
    if (scale > 5.0f) {
        timeScale = 5.0f;
    }
}

// From src/GUI/0x00518BD0_GuiMovie_SyncButtons.cpp
// FUNCTION: 0x00518BD0
void GuiMovie::SyncButtons(bool left, bool middle, bool right, int* pos) {
    if (left) {
        if ((flags34 & 0x11) == 0) {
            MouseDown(0, pos, false);
        }
    } else if ((flags34 & 0x11) != 0) {
        MouseUp(0, pos);
    }
    if (middle) {
        if ((flags34 & 0x44) == 0) {
            MouseDown(2, pos, false);
        }
    } else if ((flags34 & 0x44) != 0) {
        MouseUp(2, pos);
    }
    if (right) {
        if ((flags34 & 0x22) == 0) {
            MouseDown(1, pos, false);
            return;
        }
    } else if ((flags34 & 0x22) != 0) {
        MouseUp(1, pos);
    }
}

// From src/GUI/0x00518CB0_GuiMovie_SetActive.cpp
// FUNCTION: 0x00518CB0
void GuiMovie::SetActive(bool active) {
    this->active = active;
    if (!active) {
        RemoveFromRenderer();
    }
}

// From src/GUI/0x00518E00_GuiMovie_Rewind.cpp
// FUNCTION: 0x00518E00
void GuiMovie::Rewind() {
    if (state != 2 || (flags & 4) != 0) {
        StartSceneFromGame();
    }
    if (outroStarted) {
        Invoke("_root.Rewind", 0, 0, 0);
    }
    state = 2;
    outroStarted = false;
}

// From src/GUI/0x005191E0_GuiMovie_HasTokenObserverWithID.cpp
// FUNCTION: 0x005191E0
bool GuiMovie::HasTokenObserverWithID(unsigned int id) {
    return observersById.entries.find(id) != observersById.entries.end();
}

// From src/GUI/0x0051A3C0_GuiMovie_AddTokenObserver.cpp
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

// From src/GUI/0x0051A4A0_GuiMovie_AddTokenObserverWithID.cpp
// FUNCTION: 0x0051A4A0
unsigned int GuiMovie::AddTokenObserverWithID(unsigned int id, ECBase::ECString* tokenPath, float delay) {
    ECBase::ECString* tp = tokenPath;
    unsigned int arg = id;
    if (!HasTokenObserverWithID(arg)) {
        ECBase::ECString label(L"_cb");
        label.append((unsigned long)arg);
        GUI::ScaleformTokenObserver* obj = new GUI::ScaleformTokenObserver(this, &label, arg, tp, &label, delay);
        observersByLabel.map[label] = obj;
        observersById.entries[id] = obj;
        ((SmartData::TokenStringObserver*)obj)->Refresh();
    } else {
        void** p = &observersById.FindValue(id);
        GUI::ScaleformTokenObserver* o = (GUI::ScaleformTokenObserver*)*p;
        if (o != 0) {
            o->text = *tp;
            o->Refresh();
        }
    }
    return arg;
}
