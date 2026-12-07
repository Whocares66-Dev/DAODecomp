#include "PCH/GUIPCH.h"
#include "GUI/ScaleformTokenObserver.h"
#include "GUI/GUISystem.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "Messages/DataStream.h"
#include "VC8StringOperations.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "TexManager/TextureManager.h"
#include "gfx/GFxImageResource.h"
#include "GFxMovieView.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECStringHashParams.h"

typedef StringMap<void *, ECBase::ECString>::Map::_Mybase VoidPtrStringHash;
typedef stdext::_Hmap_traits<ECBase::ECString, void *, VoidPtrStringHash::key_compare,
                             VoidPtrStringHash::allocator_type, false>
    VoidPtrStringHashTraits;
template <> __forceinline VoidPtrStringHashTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) StringMap<void *, ECBase::ECString>::Map::iterator StringMap<
    void *, ECBase::ECString>::Map::_Mybase::lower_bound(const ECBase::ECString &);

#pragma intrinsic(_ReadWriteBarrier)

extern "C" void _ReadWriteBarrier();

extern Eclipse::IGraphicsInternal *g_graphics;

template __declspec(noinline) void std::vector<int>::resize(size_type);

template __declspec(noinline) void std::vector<GFxValue>::resize(unsigned int);

static __forceinline GFxValue &BatchValueAt(ECBase::ECDynArray<GFxValue> &values, const unsigned &index,
                                            GFxValue &fallback)
{
    if (index < values.InlineSize())
    {
        return values.CheckedAt(index);
    }
    return fallback;
}

extern Multithreading::Mutex g_observerMutex;
extern Eclipse::IGraphicsInternal *g_graphics;

Messages::ClassInfo GUI::PrintToLogWindowMessage::s_classInfo = {-1, 0};
unsigned int GUI::PrintToLogWindowMessage::GetType::s_guard;
Messages::ClassInfo GUI::GUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::GUIMessage::GetType::s_guard;

// Non-GUI COMDAT strays (GOG copies live in src/Rendering/FrameBufferEffects.cpp and src/Online/DADM.cpp):
// FUNCTION: 0x004560F0 ECBase::ECDynArray<ECBase::ECString>::At
// FUNCTION: 0x004A68B0 ECBase::ECDynArray<ECBase::ECString>::Clear

// FUNCTION: 0x00518360
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const ECBase::ECString &text, const ECBase::ECString &logType,
                                                      bool flag)
    : text4(text), text20(logType)
{
    this->flag = flag;
}

// FUNCTION: 0x005183E0
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const PrintToLogWindowMessage &other)
    : GUI::GUIMessage(other), text4(other.text4), text20(other.text20), flag(other.flag)
{
}

namespace GUI
{
class __declspec(novtable) PrintToLogWindowMessage;
}

// FUNCTION: 0x00518460
GUI::PrintToLogWindowMessage::~PrintToLogWindowMessage()
{
}

// FUNCTION: 0x005184D0
bool GuiMovie::IsShown() const
{
    return state == 2;
}

// FUNCTION: 0x005184E0
void GuiMovie::SetTimeScale(float scale)
{
    timeScale = scale;
    if (scale > 5.0f)
    {
        timeScale = 5.0f;
    }
}

// FUNCTION: 0x00518510
bool GuiMovie::IsHoldingButton() const
{
    return flags34 != 0;
}

// FUNCTION: 0x005185F0
void *GUI::PrintToLogWindowMessage::GetType()
{
    if ((GUI::PrintToLogWindowMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToLogWindowMessage::GetType::s_guard = GUI::PrintToLogWindowMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00518630
void *GUI::PrintToLogWindowMessage::Clone()
{
    return new PrintToLogWindowMessage(*this);
}

// FUNCTION: 0x005186A0
void GUI::PrintToLogWindowMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00518700
void GUI::PrintToLogWindowMessage::Read(void *archive)
{
    ((Messages::DataStream *)archive)->ReadString(&text4);
    ((Messages::DataStream *)archive)->ReadString(&text20);
    ((Messages::DataStream *)archive)->ReadBool(&flag);
}

// FUNCTION: 0x00518760 GFxImageResource::GetWidth

// FUNCTION: 0x00518780 GFxImageResource::GetHeight

// FUNCTION: 0x005187A0
void GuiMovie::AddToRenderer()
{
    outroFlag = true;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    graphics->AddGuiMovie(movieView, layer, renderTarget);
}

// FUNCTION: 0x005187F0
void GuiMovie::RemoveFromRenderer()
{
    outroFlag = false;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    if (graphics)
    {
        graphics->RemoveGuiMovie(movieView);
    }
}

// FUNCTION: 0x00518830
void GuiMovie::SetFSCommandReturnValue(const GFxValue &value)
{
    movieView->SetVariable(s_fscRetvalPath, value, GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00518850
bool GuiMovie::Invoke(const char *methodName, GFxValue *result, const GFxValue *args, unsigned int numArgs)
{
    return movieView->Invoke(methodName, result, args, numArgs);
}

// FUNCTION: 0x00518860
void GuiMovie::SendMouseMove(int *pos, bool usePosition)
{
    if (usePosition && state != 1 && pos[0] != -1 && pos[1] != -1)
    {
        int x = pos[0];
        int y = pos[1];
        GFxMouseEvent event(GFxEvent::MouseMove, 0, (Float)x, (Float)y);
        GetMovieView()->HandleEvent(event);
        return;
    }
    GFxMouseEvent event(GFxEvent::MouseMove, 0, -999.0f, -999.0f);
    GetMovieView()->HandleEvent(event);
}

// FUNCTION: 0x00518970
void GuiMovie::MouseDown(int button, int *pos, bool doubleClick)
{
    unsigned int index = doubleClick ? button + 4 : button;
    int y = pos[1];
    int x = pos[0];
    GFxMouseEvent event(GFxEvent::MouseDown, index, (Float)x, (Float)y);
    GetMovieView()->HandleEvent(event);
    flags34 |= 1u << (doubleClick ? button + 4 : button);
}

// FUNCTION: 0x00518A50
void GuiMovie::MouseUp(int button, int *pos)
{
    unsigned int bit = 1u << button;
    unsigned int doubleBit = 1u << (button + 4);
    if (flags34 & doubleBit)
    {
        int y = pos[1];
        int x = pos[0];
        GFxMouseEvent event(GFxEvent::MouseUp, button + 4, (Float)x, (Float)y);
        GetMovieView()->HandleEvent(event);
        flags34 &= (doubleBit == 0);
    }
    int y = pos[1];
    int x = pos[0];
    GFxMouseEvent event(GFxEvent::MouseUp, button, (Float)x, (Float)y);
    GetMovieView()->HandleEvent(event);
    flags34 &= (bit == 0);
}

// FUNCTION: 0x00518BD0
void GuiMovie::SyncButtons(bool left, bool middle, bool right, int *pos)
{
    if (left)
    {
        if ((flags34 & 0x11) == 0)
        {
            MouseDown(0, pos, false);
        }
    }
    else if ((flags34 & 0x11) != 0)
    {
        MouseUp(0, pos);
    }
    if (middle)
    {
        if ((flags34 & 0x44) == 0)
        {
            MouseDown(2, pos, false);
        }
    }
    else if ((flags34 & 0x44) != 0)
    {
        MouseUp(2, pos);
    }
    if (right)
    {
        if ((flags34 & 0x22) == 0)
        {
            MouseDown(1, pos, false);
            return;
        }
    }
    else if ((flags34 & 0x22) != 0)
    {
        MouseUp(1, pos);
    }
}

// FUNCTION: 0x00518CB0
void GuiMovie::SetActive(bool active)
{
    this->active = active;
    if (!active)
    {
        RemoveFromRenderer();
    }
}

// FUNCTION: 0x00518CD0
void GuiMovie::FinishSceneFromGame()
{
    int pos[2];
    pos[0] = 0;
    pos[1] = 0;
    SendMouseMove(pos, false);
    if (movieView != (GFxMovieView *)0)
    {
        Invoke("_root.FinishSceneFromGame", 0, 0, 0);
    }
    outroStarted = false;
    state = 1;
}

// FUNCTION: 0x00518D20
void GuiMovie::StartSceneFromGame()
{
    if (movieView != (GFxMovieView *)0)
    {
        Invoke("_root.StartSceneFromGame", 0, 0, 0);
    }
}

// FUNCTION: 0x00518E00
void GuiMovie::Rewind()
{
    if (state != 2 || (flags & 4) != 0)
    {
        StartSceneFromGame();
    }
    if (outroStarted)
    {
        Invoke("_root.Rewind", 0, 0, 0);
    }
    state = 2;
    outroStarted = false;
}

// FUNCTION: 0x005191E0
bool GuiMovie::HasTokenObserverWithID(unsigned int id)
{
    return observersById.entries.find(id) != observersById.entries.end();
}

// FUNCTION: 0x00519230
template <> void Map<unsigned int, GUI::ScaleformTokenObserver *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete it->second;
    entries.clear();
}

typedef Map<unsigned int, GUI::ScaleformTokenObserver *>::Tree ObserverMap;
template __declspec(noinline) void ObserverMap::_Mybase::_Erase(_Nodeptr);

// FUNCTION: 0x00519340
bool GuiMovie::HasTokenObserver(ECBase::ECString *label)
{
    return observersByLabel.HasKey(*label);
}

// FUNCTION: 0x005198D0 ECBase::ECDynArray<unsigned long>::Clear
template void ECBase::ECDynArray<unsigned long>::Clear(bool);

// FUNCTION: 0x00519A20 std::vector<GFxValue>::resize

// FUNCTION: 0x00519AA0
void GuiMovie::QueueTokenValue(unsigned int id, ECBase::ECString *value)
{
    int index = pendingTokenIds.IndexOf(id);
    if (index == -1)
    {
        pendingTokenIds.push_back(id);
        pendingTokenValues.push_back(*value);
        return;
    }
    *(ECBase::ECString *)pendingTokenValues.At(index) = *value;
}

// FUNCTION: 0x00519B00
void GuiMovie::DeliverTokens(bool force)
{
    if (!force || (flags & 0x10))
    {
        int batches = 0;
        unsigned start = 0;
        unsigned total;
        total = pendingTokenIds.size();
        _ReadWriteBarrier();
        while (total - start > 0)
        {
            unsigned count = total - start;
            ECBase::ECDynArray<const wchar_t *> names(count);
            for (unsigned i = start; i < total; ++i)
            {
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

// FUNCTION: 0x00519EC0
GuiMovie::~GuiMovie()
{
    renderTarget = (int *)0;
}

// FUNCTION: 0x00519FD0 stdext::_Hash<>::erase

static inline int ScreenWidth(const GUI::ScreenRect &rect)
{
    return rect.right;
}

static inline int ScreenHeight(const GUI::ScreenRect &rect)
{
    return rect.bottom;
}

// FUNCTION: 0x0051A040
GuiMovie::GuiMovie(const ECBase::ECString &movieName, GPtr<GFxMovieView> view, int scene, int stageWidth,
                   int stageHeight, unsigned int movieFlags)
    : name(movieName), movieView(view), sceneId(scene), flags(movieFlags), active(true), outroFlag(false), layer(-1),
      timeScale(1.0f), flags34(0), state(0), observersByLabel(0), observersById(), nextObserverId(0x7fffffff),
      renderTarget(0), pendingTokenIds(0), pendingTokenValues(0), tokenObserverAddBatch(0), tokenObserverRemoveIds(0),
      cursorName(L"standard"), sceneFlagBF(0), outroStarted(false), manualFrameAdvanceCount(0)
{
    if (flags & 1)
    {
        int width = ScreenWidth(GUI::GUIManager::Get()->GetScreenRect());
        int height = ScreenHeight(GUI::GUIManager::Get()->GetScreenRect());
        reinterpret_cast<TexManager::TextureManager::TexturePtr &>(renderTarget) =
            TexManager::TextureManager::Get()->CreateRenderTarget(&name, width, height, 1, 3, 1, 0, 0);
    }
    movieView->SetUserData(this);
    movieView->Restart();
    movieView->SetVariable("_root.Filename", movieName.ToNarrow().c_str());
    movieView->SetVariable("_root.OriginalStageWidth", GFxValue(double(stageWidth)));
    movieView->SetVariable("_root.OriginalStageHeight", GFxValue(double(stageHeight)));
}

// FUNCTION: 0x0051A2F0
void GuiMovie::Reset()
{
    RemoveFromRenderer();
    Multithreading::ScopedLock lock(&g_observerMutex, false);
    if (g_graphics && g_graphics->GetByte_0x16C())
        lock.Lock(-1);
    observersByLabel.map.clear();
    observersById.DeleteValues();
    state = 0;
}

// FUNCTION: 0x0051A3C0
unsigned int GuiMovie::AddTokenObserver(ECBase::ECString *label, ECBase::ECString *tokenPath, ECBase::ECString *extra)
{
    ECBase::ECString *lbl = label;
    unsigned int result;
    if (HasTokenObserver(lbl))
    {
        void **p = observersByLabel.FindOrDefault(*label);
        GUI::ScaleformTokenObserver *o = (GUI::ScaleformTokenObserver *)*p;
        result = o->id;
        o->Rebind(*extra);
    }
    else
    {
        unsigned int id = --nextObserverId;
        result = id;
        unsigned int key = id;
        GUI::ScaleformTokenObserver *obs = new GUI::ScaleformTokenObserver(this, lbl, id, tokenPath, extra, 0.0f);
        observersByLabel.map[*lbl] = obs;
        observersById.entries[key] = obs;
        ((SmartData::TokenStringObserver *)obs)->Refresh();
    }
    return result;
}

// FUNCTION: 0x0051A4A0
unsigned int GuiMovie::AddTokenObserverWithID(unsigned int id, ECBase::ECString *tokenPath, float delay)
{
    ECBase::ECString *tp = tokenPath;
    unsigned int arg = id;
    if (!HasTokenObserverWithID(arg))
    {
        ECBase::ECString label(L"_cb");
        label.append((unsigned long)arg);
        GUI::ScaleformTokenObserver *obj = new GUI::ScaleformTokenObserver(this, &label, arg, tp, &label, delay);
        observersByLabel.map[label] = obj;
        observersById.entries[id] = obj;
        ((SmartData::TokenStringObserver *)obj)->Refresh();
    }
    else
    {
        GUI::ScaleformTokenObserver **p = &observersById.FindValue(id);
        GUI::ScaleformTokenObserver *o = *p;
        if (o != 0)
        {
            o->text = *tp;
            o->Refresh();
        }
    }
    return arg;
}

// FUNCTION: 0x0051A5D0
Multithreading::SynchSafePointer<int> GuiMovie::BindRenderTargetImage(const ECBase::ECString &imageName, int width,
                                                                      int height)
{
    static int s_nameCounter;
    Multithreading::SynchSafePointer<int> handle(0);
    GFxImageResource *image = (GFxImageResource *)movieView->GetMovieDef()->GetResource(imageName.ToNarrow().c_str());
    if (image != 0 && (image->GetResourceTypeCode() & 0xFF00) == 0x100)
    {
        if (width == -1)
        {
            width = image->GetWidth();
        }
        if (height == -1)
        {
            height = image->GetHeight();
        }
        ECBase::ECString label;
        ECBase::ECString::Format(&label, L"%s%d", imageName.ToNarrow().c_str(), s_nameCounter++);
        reinterpret_cast<TexManager::TextureManager::TexturePtr &>(handle) =
            TexManager::TextureManager::Get()->CreateRenderTarget(&label, width, height, 1, 3, 1, 0, 1);
        GPtr<Renderer::GTextureD3D9Impl> texture =
            *(Renderer::GTextureD3D9Impl *)g_graphics->GetScaleformRenderer()->CreateTexture();
        texture->InitTextureFromResource(&handle, image->GetWidth(), image->GetHeight());
        GImageInfo *info = (GImageInfo *)image->GetImageInfo();
        info->SetTexture(texture, info->GetWidth(), info->GetHeight());
    }
    return handle;
}

namespace ProcessAddTokenObserverBatch
{
GFxValue s_defaultValue;
}

// FUNCTION: 0x0051A8B0
void GuiMovie::ProcessAddTokenObserverBatch()
{
    GFxValue &fallback = ProcessAddTokenObserverBatch::s_defaultValue;
    unsigned count = GetMovieView()->GetVariableArraySize("TokenManager.AddTokenObserverBatchData") / 3;
    if (count > 0)
    {
        tokenObserverAddBatch.resize(count * 3);
        GetMovieView()->GetVariableArray(GFxMovie::SA_Value, "TokenManager.AddTokenObserverBatchData", 0,
                                         tokenObserverAddBatch.Begin(), tokenObserverAddBatch.size());
        for (unsigned i = 0; i < count; ++i)
        {
            unsigned id = static_cast<unsigned>(BatchValueAt(tokenObserverAddBatch, 3 * i, fallback).GetNumber());
            if (BatchValueAt(tokenObserverAddBatch, 3 * i + 1, fallback).GetType() == GFxValue::VT_String)
            {
                ECBase::ECString label(BatchValueAt(tokenObserverAddBatch, 3 * i + 1, fallback).GetString());
                AddTokenObserverWithID(
                    id, &label,
                    static_cast<float>(BatchValueAt(tokenObserverAddBatch, 3 * i + 2, fallback).GetNumber()));
            }
        }
        GetMovieView()->SetVariableArraySize("TokenManager.AddTokenObserverBatchData", 0);
    }
}

// FUNCTION: 0x0051AB70
void GuiMovie::RemoveTokenObserver(ECBase::ECString *label)
{
    GUI::ScaleformTokenObserver *observer = (GUI::ScaleformTokenObserver *)*observersByLabel.FindOrDefault(*label);
    if (observer != 0)
    {
        unsigned int id = observer->id;
        observersById.entries.erase(id);
        observersByLabel.map.erase(*label);
        delete observer;
    }
}

// FUNCTION: 0x0051ABC0
void GuiMovie::RemoveTokenObserverByID(unsigned int id)
{
    GUI::ScaleformTokenObserver *observer = observersById.FindValue(id);
    if (observer != 0)
    {
        observersByLabel.map.erase(observer->other80);
        observersById.entries.erase(id);
        delete observer;
    }
}

// FUNCTION: 0x0051AC10
void GuiMovie::ProcessRemoveTokenObserverBatch()
{
    unsigned int count = GetMovieView()->GetVariableArraySize("TokenManager.RemoveTokenObserverBatchData");
    if (count > 0)
    {
        tokenObserverRemoveIds.resize(count);
        GetMovieView()->GetVariableArray(GFxMovie::SA_Int, "TokenManager.RemoveTokenObserverBatchData", 0,
                                         tokenObserverRemoveIds.Begin(), tokenObserverRemoveIds.size());
        for (unsigned int i = 0; i < count; ++i)
        {
            RemoveTokenObserverByID(tokenObserverRemoveIds[i]);
        }
        GetMovieView()->SetVariableArraySize("TokenManager.RemoveTokenObserverBatchData", 0, GFxMovie::SV_Sticky);
    }
}

// FUNCTION: 0x0051ADA0
void GuiMovie::Step(float dt, float dt2, bool gated)
{
    if (!active)
    {
        return;
    }
    if (gated && !(flags & 0x10))
    {
        return;
    }
    if (movieView != (GFxMovieView *)0)
    {
        float delta = (flags & 8) ? dt2 : dt;
        bool catchUp = (flags & 2) == 0;
        if (delta > 1.0f)
        {
            catchUp = false;
        }
        movieView->IsNoInvisibleAdvanceFlagSet();
        movieView->Advance(timeScale * delta, catchUp);
        manualFrameAdvanceCount = 0;
        ProcessRemoveTokenObserverBatch();
        ProcessAddTokenObserverBatch();
    }
    if (!outroFlag)
    {
        AddToRenderer();
    }
    if (!gated && outroStarted)
    {
        GFxValue waiting;
        GetMovieView()->GetVariable(&waiting, "_root.WaitingToBeStopped");
        if (waiting.GetType() == GFxValue::VT_String)
        {
            const char *screen = waiting.GetString();
            if (strlen(screen) != 0)
            {
                GUI::GUISystem *guiSystem = g_GUISystem;
                guiSystem->CloseScreen(ECBase::ECString(screen));
                GetMovieView()->SetVariable("_root.WaitingToBeStopped", GFxValue(), GFxMovie::SV_Sticky);
            }
        }
    }
}

// FUNCTION: 0x00510FA0
GPtr<GFxMovieView> GuiMovie::GetMovieView()
{
    return movieView;
}

const char GuiMovie::s_fscRetvalPath[] = "_root.fsc_retval";

template <>
inline __declspec(noinline) void *&stdext::hash_map<ECBase::ECString, void *>::operator[](
    const ECBase::ECString &_Keyval)
{
    iterator _Where = this->lower_bound(_Keyval);
    if (_Where == this->end())
        _Where = this->insert(value_type(_Keyval, mapped_type())).first;
    return (*_Where).second;
}

namespace OC3Ent
{
namespace Face
{
class FxAnimSet;
} // namespace Face
} // namespace OC3Ent

typedef StringMap<OC3Ent::Face::FxAnimSet *, ECBase::ECString>::Map AnimSetKeyMap;

template __declspec(noinline) AnimSetKeyMap::size_type AnimSetKeyMap::_Mybase::erase(const ECBase::ECString &);
