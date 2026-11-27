#include "FloatyLayer.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "GFxMovieView.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "EC/WorldTimer.h"

extern GUI::ScaleformManager* g_scaleformManager;
extern ECBase::ECString g_floatyLayerMovieName;
extern CClientExoApp* g_clientExoApp;

extern ECBase::ECDynArray<unsigned int> g_floatyBatchCreateIDs;
extern ECBase::ECDynArray<int> g_floatyBatchCreateSymbolIDs;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchDestroyIDs;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchShowIDs;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchHideIDs;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageIDs;
extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateMessageStrings;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateMessageStyles;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageColours;
extern ECBase::ECDynArray<float> g_floatyBatchUpdateMessageDurations;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateStatsIDs;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsFlags;
extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateStatsNames;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsCurrentHealths;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsTotalHealths;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsRanks;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateIconIDs;
extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateIconNames;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenIDs;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenTypes;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenXs;
extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenYs;

template<> inline __declspec(noinline) bool std::vector<unsigned int>::empty() const {
    return size() == 0;
}
template<> inline __declspec(noinline) bool std::vector<void*>::empty() const {
    return size() == 0;
}
template<> inline __declspec(noinline) void std::vector<void*>::push_back(void* const& _Val) {
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}
template<> inline __declspec(noinline) void std::vector<float>::push_back(const float& _Val) {
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}
template<> inline __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int& _Val) {
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}
template<> inline __declspec(noinline) void std::vector<const wchar_t*>::_Tidy() {
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}
template<> inline __declspec(noinline) unsigned int& std::map<unsigned int, unsigned int>::operator[](const unsigned int& _Keyval) {
    iterator _Where = this->lower_bound(_Keyval);
    if (_Where == this->end() || this->comp(_Keyval, this->_Key(_Where._Mynode())))
        _Where = this->insert(_Where, value_type(_Keyval, 0));
    return ((*_Where).second);
}

static __forceinline float FloatyX(const Floaty* f) { return f->unk40.x; }
static __forceinline float FloatyY(const Floaty* f) { return f->unk40.y; }

template<class T>
static __forceinline bool VecEmpty(const ECBase::ECDynArray<T>& v) { return v.size() == 0; }
template<class T>
static __forceinline const T* VecData(const ECBase::ECDynArray<T>& v) {
    if (!VecEmpty(v)) return &*v.begin();
    return 0;
}

// The map walk through an "at end" predicate (negated at every use), and the array data through a negated
// "is empty" predicate: same bytes as the plain tests, but the forms the original's register choices need.
typedef Map<unsigned int, Floaty*> FMap;
static __forceinline bool Done(const FMap::Iterator& i) { return !i.valid; }
static __forceinline const unsigned int& MKey(const FMap& m, const FMap::Iterator& i) { if (!Done(i)) return i.it->first; return m.key; }
static __forceinline Floaty* const& MValue(const FMap& m, const FMap::Iterator& i) { if (!Done(i)) return i.it->second; return m.defaultValue; }
static __forceinline void MNext(const FMap& m, FMap::Iterator& i) { if (!Done(i)) { ++i.it; if (i.it == const_cast<FMap::Tree&>(m.entries).end()) i.valid = false; } }

// FUNCTION: 0x0063E5B0
void FloatyLayer::Update()
{
    if (!pad_0014) {
        return;
    }
    GuiMovie* movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie == 0) {
        return;
    }

    unsigned int count = floaties.entries.size();
    unk20.ReserveIfAboveSize(count);
    unk30.ReserveIfAboveSize(count * 5);
    unk40.ReserveIfAboveSize(count);

    Map<unsigned int, unsigned int> messageCounts;

    {
        Map<unsigned int, Floaty*>::Iterator it;
        for (floaties.Begin(it); !Done(it); MNext(floaties, it)) {
            Floaty* f = MValue(floaties, it);
            if (f->IsKind(2)) {
                CGameObject* obj = (CGameObject*)f->unk10;
                messageCounts.entries[obj->CGameObject_data.Get()]++;
            }
        }

        for (floaties.Begin(it); !Done(it); ) {
            unsigned int id = MKey(floaties, it);
            Floaty* f = MValue(floaties, it);
            MNext(floaties, it);

            if (!g_floatyBatchCreateIDs.VectorContains(id)) {
                if (f->unk28 != 0 && f->unk14 > 0 && !f->unk20) {
                    f->Update(g_clientExoApp->worldTimer->GetDeltaSeconds());
                }
                if (f->unk20) {
                    if (f->IsKind(2)) {
                        CGameObject* obj = (CGameObject*)f->unk10;
                        messageCounts.entries[obj->CGameObject_data.Get()]--;
                    }
                    RemoveFloaty(id);
                } else {
                    unsigned int offset = 0;
                    if (f->IsKind(2)) {
                        CGameObject* obj = (CGameObject*)f->unk10;
                        offset = messageCounts.entries[obj->CGameObject_data.Get()];
                    }
                    if (f->unk21 || offset != (unsigned int)f->unk24) {
                        float dist = f->unk40.z;
                        float distScale = CalcDistanceScale(dist);
                        float nearScale = CalcNearScale(dist);
                        unk20.push_back(*(void* const*)&id);
                        unk30.push_back(FloatyX(f));
                        unk30.push_back(FloatyY(f));
                        unk30.push_back(dist);
                        unk30.push_back(distScale);
                        unk30.push_back(nearScale);
                        unk40.push_back(offset);
                    }
                    f->unk24 = (int)offset;
                    if (f->IsKind(2)) {
                        CGameObject* obj = (CGameObject*)f->unk10;
                        messageCounts.entries[obj->CGameObject_data.Get()]--;
                    }
                }
            }
        }
    }

    bool anyUpdates = false;
    if (!g_floatyBatchCreateIDs.empty()) {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchCreateIDs", 0, VecData(g_floatyBatchCreateIDs), g_floatyBatchCreateIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchCreateSymbolIDs", 0, g_floatyBatchCreateSymbolIDs.GetData(), g_floatyBatchCreateSymbolIDs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchDestroyIDs.empty()) {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchDestroyIDs", 0, VecData(g_floatyBatchDestroyIDs), g_floatyBatchDestroyIDs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchShowIDs.empty()) {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchShowIDs", 0, VecData(g_floatyBatchShowIDs), g_floatyBatchShowIDs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchHideIDs.empty()) {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchHideIDs", 0, VecData(g_floatyBatchHideIDs), g_floatyBatchHideIDs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!unk20.empty()) {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateIDs", 0, VecData(unk20), unk20.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float, "FloatyLayer.BatchUpdatePositionsScalesAlphas", 0, unk30.GetData(), unk30.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffsets", 0, VecData(unk40), unk40.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateMessageIDs.empty()) {
        ECBase::ECDynArray<const wchar_t*> ptrs(g_floatyBatchUpdateMessageStrings.size());
        for (unsigned int i = 0; i < g_floatyBatchUpdateMessageStrings.size(); ++i) {
            ptrs[i] = g_floatyBatchUpdateMessageStrings[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateMessageIDs", 0, VecData(g_floatyBatchUpdateMessageIDs), g_floatyBatchUpdateMessageIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "FloatyLayer.BatchUpdateMessageStrings", 0, ptrs.GetData(), ptrs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateMessageStyles", 0, g_floatyBatchUpdateMessageStyles.GetData(), g_floatyBatchUpdateMessageStyles.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateMessageColours", 0, VecData(g_floatyBatchUpdateMessageColours), g_floatyBatchUpdateMessageColours.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Float, "FloatyLayer.BatchUpdateMessageDurations", 0, g_floatyBatchUpdateMessageDurations.GetData(), g_floatyBatchUpdateMessageDurations.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateStatsIDs.empty()) {
        ECBase::ECDynArray<const wchar_t*> ptrs(g_floatyBatchUpdateStatsNames.size());
        for (unsigned int i = 0; i < g_floatyBatchUpdateStatsNames.size(); ++i) {
            ptrs[i] = g_floatyBatchUpdateStatsNames[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsIDs", 0, VecData(g_floatyBatchUpdateStatsIDs), g_floatyBatchUpdateStatsIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsFlags", 0, g_floatyBatchUpdateStatsFlags.GetData(), g_floatyBatchUpdateStatsFlags.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "FloatyLayer.BatchUpdateStatsNames", 0, ptrs.GetData(), ptrs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsCurrentHealths", 0, g_floatyBatchUpdateStatsCurrentHealths.GetData(), g_floatyBatchUpdateStatsCurrentHealths.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsTotalHealths", 0, g_floatyBatchUpdateStatsTotalHealths.GetData(), g_floatyBatchUpdateStatsTotalHealths.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateStatsRanks", 0, g_floatyBatchUpdateStatsRanks.GetData(), g_floatyBatchUpdateStatsRanks.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateIconIDs.empty()) {
        ECBase::ECDynArray<const wchar_t*> ptrs(g_floatyBatchUpdateIconNames.size());
        for (unsigned int i = 0; i < g_floatyBatchUpdateIconNames.size(); ++i) {
            ptrs[i] = g_floatyBatchUpdateIconNames[i].c_str();
        }
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateIconIDs", 0, VecData(g_floatyBatchUpdateIconIDs), g_floatyBatchUpdateIconIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_StringW, "FloatyLayer.BatchUpdateIconNames", 0, ptrs.GetData(), ptrs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }
    if (!g_floatyBatchUpdateOffscreenIDs.empty()) {
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenIDs", 0, VecData(g_floatyBatchUpdateOffscreenIDs), g_floatyBatchUpdateOffscreenIDs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenTypes", 0, VecData(g_floatyBatchUpdateOffscreenTypes), g_floatyBatchUpdateOffscreenTypes.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenXs", 0, VecData(g_floatyBatchUpdateOffscreenXs), g_floatyBatchUpdateOffscreenXs.size(), GFxMovie::SV_Sticky);
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "FloatyLayer.BatchUpdateOffscreenYs", 0, VecData(g_floatyBatchUpdateOffscreenYs), g_floatyBatchUpdateOffscreenYs.size(), GFxMovie::SV_Sticky);
        anyUpdates = true;
    }

    if (anyUpdates) {
        movie->Invoke("FloatyLayer.ProcessBatchUpdates", 0, 0, 0);
    }

    unk20.FUN_005198D0(false);
    unk30.Clear(false);
    unk40.Clear(false);
    g_floatyBatchCreateIDs.FUN_005198D0(false);
    g_floatyBatchCreateSymbolIDs.FUN_005198D0(false);
    g_floatyBatchDestroyIDs.FUN_005198D0(false);
    g_floatyBatchShowIDs.FUN_005198D0(false);
    g_floatyBatchHideIDs.FUN_005198D0(false);
    g_floatyBatchUpdateMessageIDs.FUN_005198D0(false);
    g_floatyBatchUpdateMessageStrings.Clear(false);
    g_floatyBatchUpdateMessageStyles.FUN_005198D0(false);
    g_floatyBatchUpdateMessageColours.FUN_005198D0(false);
    g_floatyBatchUpdateMessageDurations.Clear(false);
    g_floatyBatchUpdateStatsIDs.FUN_005198D0(false);
    g_floatyBatchUpdateStatsFlags.FUN_005198D0(false);
    g_floatyBatchUpdateStatsNames.Clear(false);
    g_floatyBatchUpdateStatsCurrentHealths.FUN_005198D0(false);
    g_floatyBatchUpdateStatsTotalHealths.FUN_005198D0(false);
    g_floatyBatchUpdateStatsRanks.FUN_005198D0(false);
    g_floatyBatchUpdateIconIDs.FUN_005198D0(false);
    g_floatyBatchUpdateIconNames.Clear(false);
    g_floatyBatchUpdateOffscreenIDs.FUN_005198D0(false);
    g_floatyBatchUpdateOffscreenTypes.Clear(false);
    g_floatyBatchUpdateOffscreenXs.Clear(false);
    g_floatyBatchUpdateOffscreenYs.Clear(false);
}
