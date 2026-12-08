#pragma once
namespace Graphics { class Texture; }
#include <stddef.h>
#include "Input.h"
// One open Scaleform movie of the GUI (ScaleformManager's movie set). No RTTI
// and no virtual functions: the exe stores no vftable pointer at +0 (the
// constructor 0x0051A040 starts with the name string).
//
// Size 0x108: `push 0x108` before operator new (0x00413660) in
// ScaleformManager::OpenMovie 0x00514B6A, the constructor called at 0x00514BE7
// (structs.csv GuiMovie.sizeof).
//
// Strings are ECBase::ECString: the name is copied at 0x0051A078 by the
// constructor 0x004C2510 (the library's
// basic_string<wchar_t,char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>
// copy constructor), and +0xE4 is built from a wide literal by
// ECString::ECString(const wchar_t*) 0x004C2480; the destructor releases the
// name and cursorName with 0x004C0DB0 (std::wstring::~wstring, the pool
// string's). No std::wstring (0x004057D0 family) is called.
//
// Members, with the instruction that proves each offset and width (constructor
// 0x0051A040 unless noted):
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include "StringMap.h"
#include "Multithreading/SynchSafePointer.h"
#include "gfx/GRefCount.h"

class GFxMovieView;
class GFxValue;
namespace GUI
{
class ScaleformTokenObserver;
}

class GuiMovie
{
  public:
    // 0x0051A040, ret 0x18 (six stack arguments). arg1 is copied into +0x00
    // (0x0051A078); arg2 is the view, taken with its AddRef (call [[ebp+8]],
    // 0x0051A08A) and stored at +0x1C; arg3 is stored at +0x20 (0x0051A0A3); arg4
    // and arg5 are read with fild at 0x0051A28F and set as
    // _root.OriginalStageWidth / _root.OriginalStageHeight (0x0051A2AA,
    // 0x0051A288), so they are the stage's width and height; arg6 is stored at
    // +0x24 (0x0051A0AF).
    GuiMovie(const ECBase::ECString &name, GPtr<GFxMovieView> view, int sceneId, int stageWidth, int stageHeight,
             unsigned int flags);
    ~GuiMovie(); // 0x00519EC0

    void AddToRenderer();              // 0x005187A0
    void RemoveFromRenderer();         // 0x005187F0
    void SetActive(bool active);       // 0x00518CB0
    void SetTimeScale(float scale);    // 0x005184E0
    bool IsShown() const;              // 0x005184D0: state == 2
    bool IsHoldingButton() const;      // 0x00518510: flags34 != 0
    GPtr<GFxMovieView> GetMovieView(); // 0x00510FA0 (returned through the hidden
                                       // result slot, with an AddRef)

    // 0x00518850: one `jmp [[ecx+0x1C]->vtable+0x48]` with the arguments
    // untouched
    bool Invoke(const char *methodName, GFxValue *result, const GFxValue *args, unsigned int numArgs);
    // 0x00518830, ret 4: slot 0x2C of the view (GFxMovie::SetVariable(path, const
    // GFxValue&, type)) gets the argument as its second parameter (push edx) and
    // 1 (SV_Sticky) as its third, with the path "_root.fsc_retval" (0x00AF56D0)
    void SetFSCommandReturnValue(const GFxValue &value);
    // 0x00AF56D0 (library: GuiMovie::s_fscRetvalPath): "_root.fsc_retval", the
    // variable an fscommand handler answers in (SetFSCommandReturnValue,
    // GuiFSCommand::ListMemberNames 0x00520340, the ListTactic* handlers)
    static const char s_fscRetvalPath[];

    // 0x00518860, ret 8: when the second argument is set, the state (+0x38) is
    // not 1 and neither coordinate of the first is -1, the event carries the two
    // ints (fild, 0x005188AE/0x005188BF); otherwise a fixed default (0x005188FD)
    void SendMouseMove(Input::AxisPoint *pos, bool usePosition);
    void MouseDown(int button, Input::AxisPoint *pos, bool doubleClick); // 0x00518970, ret 0xC
    void MouseUp(int button, Input::AxisPoint *pos);                  // 0x00518A50, ret 8
    void SyncButtons(bool left, bool middle, bool right,
                     Input::AxisPoint *pos); // 0x00518BD0, ret 0x10

    void FinishSceneFromGame();                 // 0x00518CD0
    void StartSceneFromGame();                  // 0x00518D20
    void Rewind();                              // 0x00518E00
    void Reset();                               // 0x0051A2F0
    void Step(float dt, float dt2, bool gated); // 0x0051ADA0, ret 0xC

    // Token observers. The label map (+0x3C) and the id map (+0x84) both store
    // the object made by operator new 0xA0 (0x0051A421) and constructed by
    // 0x00524A80 (GUI::ScaleformTokenObserver::ScaleformTokenObserver); their
    // value type is void* in the library's own names
    // (hash_map<ECString,void*>::operator[] 0x0084A670).
    bool HasTokenObserver(ECBase::ECString *label); // 0x00519340, ret 4
    bool HasTokenObserverWithID(unsigned int id);   // 0x005191E0
    void DeleteTokenObserversByID();                // 0x00519230
    void QueueTokenValue(unsigned int id,
                         ECBase::ECString *value); // 0x00519AA0, ret 8
    void DeliverTokens(bool force);                // 0x00519B00
    unsigned int AddTokenObserver(ECBase::ECString *label, ECBase::ECString *tokenPath,
                                  ECBase::ECString *extra); // 0x0051A3C0, ret 0xC
    unsigned int AddTokenObserverWithID(unsigned int id, ECBase::ECString *tokenPath,
                                        float delay);  // 0x0051A4A0, ret 0xC
    void ProcessAddTokenObserverBatch();               // 0x0051A8B0
    void ProcessRemoveTokenObserverBatch();            // 0x0051AC10
    void RemoveTokenObserver(ECBase::ECString *label); // 0x0051AB70, ret 4 (the key of
                                                       // StringMap::FindOrDefault 0x00680000)
    void RemoveTokenObserverByID(unsigned int id);     // 0x0051ABC0, ret 4
    Multithreading::SynchSafePointer<Graphics::Texture> BindRenderTargetImage(const ECBase::ECString &imageName, int width,
                                                                int height); // 0x0051A5D0

    ECBase::ECString name;        // +0x00, 0x1C: copy constructor 0x004C2510 at
                                  // 0x0051A078 (structs.csv)
    GPtr<GFxMovieView> movieView; // +0x1C: mov [esi+0x1C],ebp at 0x0051A093 after
                                  // the inline AddRef; released by the
                                  //        destructor through [[ecx+8]+4] with
                                  //        edx = 0 (0x00519FA5)
    int sceneId;                  // +0x20: mov [esi+0x20],ecx at 0x0051A0A3 (constructor argument 3)
    unsigned int flags;           // +0x24: mov [esi+0x24],edx at 0x0051A0AF (argument 6);
                                  // tests at 0x0051ADDA (0x10),
                                  //        0x0051ADF0 (8), 0x00518E09 (4), 0x0051A171 (1)
    bool active;                  // +0x28: mov byte [esi+0x28],1 at 0x0051A0B2
    bool outroFlag;               // +0x29: byte store at 0x0051A0B6 (0), 0x005187B2 (1,
                                  // AddToRenderer)
    char pad_002A[2];             // +0x2A: nothing reads or writes it
    int layer;                    // +0x2C: mov [esi+0x2C],-1 at 0x0051A0B9; OpenMovie stores its
                                  // argument (0x00514BFA)
    float timeScale;              // +0x30: fld1 / fstp at 0x0051A096 (1.0f); SetTimeScale
                                  // 0x005184E0
    unsigned int flags34;         // +0x34: mov [esi+0x34],ebx (0) at 0x0051A0C0; button
                                  // bits, MouseDown 0x00518A39
    int state;                    // +0x38: 0 in the constructor; 1 in FinishSceneFromGame, 2 in
                                  // Rewind
    // +0x3C, 0x48 bytes: the constructor 0x0084A7D0 (StringMap<?>::StringMap, one
    // argument pushed 0 at 0x0051A0A6) on +0x3C, 0x28 (hash_map) + a string at
    // +0x28 (ECString, 0x0084A814) + the default at +0x44 (4 bytes); destroyed by
    // 0x00519760 (the hash_map's tidy, the string at +0x28 with 0x004C0DB0).
    // Lookups through StringMap<?>:: FindOrDefault 0x00680000 and
    // hash_map<ECString,void*>::operator[] 0x0084A670 (AddTokenObserver
    // 0x0051A459).
    StringMap<void *, ECBase::ECString> observersByLabel; // +0x3C
    // +0x84, 0x14 bytes: a std::map head built by _Buynode 0x0051F0D0 (0x0051A0D8
    // into +0x88, size at +0x8C), the key at +0x90 and the default 0 at +0x94
    // (0x0051A0F8: mov [edi+0x10],ebx): Map<unsigned int,?>, whose FindValue
    // 0x0051F4F0 and operator[] 0x0051FD90 AddTokenObserver and
    // RemoveTokenObserverByID call on +0x84.
    Map<unsigned int, GUI::ScaleformTokenObserver *> observersById; // +0x84
    int nextObserverId;                                             // +0x98: 0x7FFFFFFF at 0x0051A109; decremented in
                                                                    // AddTokenObserver (0x0051A414)
    // +0x9C, 8 bytes: constructor 0x00534A70
    // (SynchSafePointer<?>::SynchSafePointer, push 0) at 0x0051A113; released by
    // 0x00538F30 in the destructor; operator=(const SynchSafePointer&) 0x004F4710
    // stores the render target handle of BindRenderTargetImage at 0x0051A1DA;
    // AddToRenderer passes its address to the renderer (0x005187B8). The pointee
    // class is not shown by the exe (the library writes SynchSafePointer<?>);
    // <int> is the spelling this project's other holders of the same handle use
    // (GuiMovieEntry::safePtr, FBRenderTargetResource).
    Multithreading::SynchSafePointer<Graphics::Texture> renderTarget;      // +0x9C
    ECBase::ECDynArray<unsigned int> pendingTokenIds;        // +0xA4: IndexOf<unsigned int> 0x0063C4B0 at 0x00519AB1
                                                             // in QueueTokenValue
    ECBase::ECDynArray<ECBase::ECString> pendingTokenValues; // +0xB4: ECDynArray<ECString> constructor 0x0040D670
                                                             // (0x0051A135), push_back 0x0040AB40
    ECBase::ECDynArray<GFxValue>
        tokenObserverAddBatch; // +0xC4: ECDynArray<GFxValue> constructor 0x005199B0 (0x0051A146)
    // +0xD4: the constructor 0x0040D610 (0x0051A157; a folded ECDynArray<4-byte>
    // body); ProcessRemoveTokenObserverBatch 0x0051AC10 falls back to
    // ECDynArray<int>::s_default (0x00C2A8D4) past its end, so the elements are
    // int
    ECBase::ECDynArray<int> tokenObserverRemoveIds;
    ECBase::ECString cursorName; // +0xE4: constructed from the literal L"standard"
                                 // (0x00AE01F0) by 0x004C2480 at 0x0051A16C;
                                 //        GuiFSCommand::SetCursor 0x0051C466 assigns it
                                 //        (0x004C2AB0)
    unsigned char sceneFlagBF;   // +0x100: mov byte [esi+0x100],bl (0) at 0x0051A17A;
                                 // GUISystem::OpenScreen 0x00523C5B stores its scene's +0xBF byte
    bool outroStarted;           // +0x101: byte 0 at 0x0051A180; PlayOutro 0x00511A34 sets
                                 // 1; Step tests it (0x0051AE72)
    char pad_0102[2];            // +0x102: nothing reads or writes it
    int manualFrameAdvanceCount; // +0x104: GuiFSCommand::AdvanceFrame caps it at 2; Step resets it
};

typedef char GuiMovie_size[sizeof(GuiMovie) == 0x108 ? 1 : -1];
typedef char GuiMovie_off_name[offsetof(GuiMovie, name) == 0 ? 1 : -1];
typedef char GuiMovie_off_movieView[offsetof(GuiMovie, movieView) == 0x1C ? 1 : -1];
typedef char GuiMovie_off_sceneId[offsetof(GuiMovie, sceneId) == 0x20 ? 1 : -1];
typedef char GuiMovie_off_flags[offsetof(GuiMovie, flags) == 0x24 ? 1 : -1];
typedef char GuiMovie_off_active[offsetof(GuiMovie, active) == 0x28 ? 1 : -1];
typedef char GuiMovie_off_outroFlag[offsetof(GuiMovie, outroFlag) == 0x29 ? 1 : -1];
typedef char GuiMovie_off_layer[offsetof(GuiMovie, layer) == 0x2C ? 1 : -1];
typedef char GuiMovie_off_timeScale[offsetof(GuiMovie, timeScale) == 0x30 ? 1 : -1];
typedef char GuiMovie_off_flags34[offsetof(GuiMovie, flags34) == 0x34 ? 1 : -1];
typedef char GuiMovie_off_state[offsetof(GuiMovie, state) == 0x38 ? 1 : -1];
typedef char GuiMovie_off_observersByLabel[offsetof(GuiMovie, observersByLabel) == 0x3C ? 1 : -1];
typedef char GuiMovie_off_observersById[offsetof(GuiMovie, observersById) == 0x84 ? 1 : -1];
typedef char GuiMovie_off_nextObserverId[offsetof(GuiMovie, nextObserverId) == 0x98 ? 1 : -1];
typedef char GuiMovie_off_renderTarget[offsetof(GuiMovie, renderTarget) == 0x9C ? 1 : -1];
typedef char GuiMovie_off_pendingTokenIds[offsetof(GuiMovie, pendingTokenIds) == 0xA4 ? 1 : -1];
typedef char GuiMovie_off_pendingTokenValues[offsetof(GuiMovie, pendingTokenValues) == 0xB4 ? 1 : -1];
typedef char GuiMovie_off_tokenObserverAddBatch[offsetof(GuiMovie, tokenObserverAddBatch) == 0xC4 ? 1 : -1];
typedef char GuiMovie_off_tokenObserverRemoveIds[offsetof(GuiMovie, tokenObserverRemoveIds) == 0xD4 ? 1 : -1];
typedef char GuiMovie_off_cursorName[offsetof(GuiMovie, cursorName) == 0xE4 ? 1 : -1];
typedef char GuiMovie_off_sceneFlagBF[offsetof(GuiMovie, sceneFlagBF) == 0x100 ? 1 : -1];
typedef char GuiMovie_off_outroStarted[offsetof(GuiMovie, outroStarted) == 0x101 ? 1 : -1];
typedef char GuiMovie_off_manualFrameAdvanceCount[offsetof(GuiMovie, manualFrameAdvanceCount) == 0x104 ? 1 : -1];
