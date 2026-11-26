#include "GuiMovie.h"
#include "GUI/ScaleformTokenObserver.h"
#include <vector>
#include <windows.h>
#include "gfx/GFxPlayer.h"

template <>
StringMap<void*, ECBase::ECString>::Map::iterator StringMap<void*, ECBase::ECString>::Map::_Mybase::lower_bound(
    const ECBase::ECString&);

#pragma intrinsic(_ReadWriteBarrier)

extern "C" void _ReadWriteBarrier();

// From src/GUI/GuiMovie.cpp

// FUNCTION: 0x005184D0
bool GuiMovie::IsShown() const
{
    return state == 2;
}

// From src/GUI/0x005184E0_GuiMovie_SetTimeScale.cpp
// FUNCTION: 0x005184E0
void GuiMovie::SetTimeScale(float scale)
{
    timeScale = scale;
    if (scale > 5.0f) {
        timeScale = 5.0f;
    }
}

// From src/GUI/0x00518BD0_GuiMovie_SyncButtons.cpp
// FUNCTION: 0x00518BD0
void GuiMovie::SyncButtons(bool left, bool middle, bool right, int* pos)
{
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
void GuiMovie::SetActive(bool active)
{
    this->active = active;
    if (!active) {
        RemoveFromRenderer();
    }
}

// From src/GUI/0x00518E00_GuiMovie_Rewind.cpp
// FUNCTION: 0x00518E00
void GuiMovie::Rewind()
{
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
bool GuiMovie::HasTokenObserverWithID(unsigned int id)
{
    return observersById.entries.find(id) != observersById.entries.end();
}

// From src/GUI/0x0051A3C0_GuiMovie_AddTokenObserver.cpp
// FUNCTION: 0x0051A3C0
unsigned int GuiMovie::AddTokenObserver(ECBase::ECString* label, ECBase::ECString* tokenPath, ECBase::ECString* extra)
{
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
unsigned int GuiMovie::AddTokenObserverWithID(unsigned int id, ECBase::ECString* tokenPath, float delay)
{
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

// From src/GUI/0x00519B00_GuiMovie_DeliverTokens.cpp
// FUNCTION: 0x00519B00
void GuiMovie::DeliverTokens(bool force)
{
    if (!force || (flags & 0x10)) {
        int batches = 0;
        unsigned start = 0;
        unsigned total;
        total = pendingTokenIds.size();
        _ReadWriteBarrier();
        while (total - start > 0) {
            unsigned count = total - start;
            ECBase::ECDynArray<const wchar_t*> names(count);
            for (unsigned i = start; i < total; ++i) {
                names[i - start] = pendingTokenValues[i].c_str();
            }
            GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "TokenManager.BatchTokenReplacementCallbackIDs", 0,
                &pendingTokenIds[start], count, GFxMovie::SV_Sticky);
            GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "TokenManager.BatchTokenReplacementValues", 0,
                names.GetData(), names.size(), GFxMovie::SV_Sticky);
            Invoke("TokenManager.PerformBatchTokenReplacements", 0, 0, 0);
            ++batches;
            start = total;
            total = pendingTokenIds.size();
            if (batches > 10)
                break;
        }
        pendingTokenIds.Clear(false);
        pendingTokenValues.Clear(false);
    }
}

// From src/GUI/0x00519340_GuiMovie_HasTokenObserver.cpp
// FUNCTION: 0x00519340
bool GuiMovie::HasTokenObserver(ECBase::ECString* label)
{
    return observersByLabel.HasKey(*label);
}
