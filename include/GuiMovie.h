#pragma once
// Drafted by tools/gen_headers.py for GuiMovie: verify and fix; every line is from what matched files prove.
// sizeof 0x108 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxValue.h"
#include <map>
#include <string>
#include <vector>
#include <stddef.h>
class MovieCallback; class MovieView; class TokenList;
namespace Graphics { class Texture; }

class GuiMovie {
public:
    void AddToRenderer();  // 0x005187A0
    unsigned int AddTokenObserver(std::wstring* label, std::wstring* tokenPath, std::wstring* extra);  // 0x0051A3C0
    unsigned int AddTokenObserverWithID(unsigned int id, std::wstring* tokenPath, float delay);  // 0x0051A4A0
    Multithreading::SynchSafePointer<Graphics::Texture> BindRenderTargetImage( std::wstring* imageName, int width, int height);  // 0x0051A5D0
    void DeleteTokenObserversByID();  // 0x00519230
    void DeliverTokens(bool force);  // 0x00519B00
    void FinishSceneFromGame();  // 0x00518CD0
    void* GetMovieView();  // 0x00510FA0
    bool HasTokenObserverWithID(unsigned int id);  // 0x005191E0
    void Invoke(const char* method, void* a, void* b, int c);  // 0x00518850
    bool IsHoldingButton() const;  // 0x00518510
    bool IsShown() const;  // 0x005184D0
    void MouseDown(int button, int* pos, bool doubleClick);  // 0x00518970
    void MouseUp(int button, int* pos);  // 0x00518A50
    void ProcessAddTokenObserverBatch();  // 0x0051A8B0
    void ProcessRemoveTokenObserverBatch();  // 0x0051AC10
    void QueueTokenValue(unsigned int id, std::wstring* value);  // 0x00519AA0
    void RemoveFromRenderer();  // 0x005187F0
    void RemoveTokenObserver(void* label);  // 0x0051AB70
    void RemoveTokenObserverByID(unsigned int id);  // 0x0051ABC0
    void Reset();  // 0x0051A2F0
    void Rewind();  // 0x00518E00
    void SendMouseMove(int* pos, bool doubleClick);  // 0x00518860
    void SetActive(bool active);  // 0x00518CB0
    void SetFSCommandReturnValue(int value);  // 0x00518830
    void SetTimeScale(float scale);  // 0x005184E0
    void StartSceneFromGame();  // 0x00518D20
    void Step(float dt, float dt2, bool gated);  // 0x0051ADA0
    void SyncButtons(bool left, bool middle, bool right, int* pos);  // 0x00518BD0
    ~GuiMovie();  // 0x00519EC0

    std::wstring name;  // +0x0 structs.csv
    MovieView* movieView;  // +0x1C
    char pad_0020[0x4];  // +0x20 nothing proves a field here
    unsigned int flags;  // +0x24
    bool active;  // +0x28
    bool outroFlag;  // +0x29
    char pad_002A[0x2];  // +0x2A nothing proves a field here
    int layer;  // +0x2C structs.csv
    float timeScale;  // +0x30
    unsigned int flags34;  // +0x34
    int state;  // +0x38
    int tokenMapRaw[18];  // +0x3C
    std::map<unsigned int, int> tokenObservers;  // +0x84
    char pad_0090[0x8];  // +0x90 nothing proves a field here
    int nextObserverId;  // +0x98 structs.csv
    int unk9C;  // +0x9C
    char pad_00A0[0x4];  // +0xA0 nothing proves a field here
    std::vector<unsigned int> pendingTokenIds;  // +0xA4
    ECBase::ECDynArray<std::wstring> pendingTokenValues;  // +0xB4 structs.csv
    std::vector<GFxValue> vec_C4;  // +0xC4
    ECBase::ECDynArray<int> vec_D4;  // +0xD4
    std::wstring cursorName;  // +0xE4
    unsigned char unk100;  // +0x100
    bool outroStarted;  // +0x101
    char pad_0102[0x2];  // +0x102 nothing proves a field here
    int n104;  // +0x104
};
typedef char GuiMovie_off_name[offsetof(GuiMovie, name) == 0x0 ? 1 : -1];
typedef char GuiMovie_off_movieView[offsetof(GuiMovie, movieView) == 0x1C ? 1 : -1];
typedef char GuiMovie_off_flags[offsetof(GuiMovie, flags) == 0x24 ? 1 : -1];
typedef char GuiMovie_off_active[offsetof(GuiMovie, active) == 0x28 ? 1 : -1];
typedef char GuiMovie_off_outroFlag[offsetof(GuiMovie, outroFlag) == 0x29 ? 1 : -1];
typedef char GuiMovie_off_layer[offsetof(GuiMovie, layer) == 0x2C ? 1 : -1];
typedef char GuiMovie_off_timeScale[offsetof(GuiMovie, timeScale) == 0x30 ? 1 : -1];
typedef char GuiMovie_off_flags34[offsetof(GuiMovie, flags34) == 0x34 ? 1 : -1];
typedef char GuiMovie_off_state[offsetof(GuiMovie, state) == 0x38 ? 1 : -1];
typedef char GuiMovie_off_tokenMapRaw[offsetof(GuiMovie, tokenMapRaw) == 0x3C ? 1 : -1];
typedef char GuiMovie_off_tokenObservers[offsetof(GuiMovie, tokenObservers) == 0x84 ? 1 : -1];
typedef char GuiMovie_off_nextObserverId[offsetof(GuiMovie, nextObserverId) == 0x98 ? 1 : -1];
typedef char GuiMovie_off_unk9C[offsetof(GuiMovie, unk9C) == 0x9C ? 1 : -1];
typedef char GuiMovie_off_pendingTokenIds[offsetof(GuiMovie, pendingTokenIds) == 0xA4 ? 1 : -1];
typedef char GuiMovie_off_pendingTokenValues[offsetof(GuiMovie, pendingTokenValues) == 0xB4 ? 1 : -1];
typedef char GuiMovie_off_vec_C4[offsetof(GuiMovie, vec_C4) == 0xC4 ? 1 : -1];
typedef char GuiMovie_off_vec_D4[offsetof(GuiMovie, vec_D4) == 0xD4 ? 1 : -1];
typedef char GuiMovie_off_cursorName[offsetof(GuiMovie, cursorName) == 0xE4 ? 1 : -1];
typedef char GuiMovie_off_unk100[offsetof(GuiMovie, unk100) == 0x100 ? 1 : -1];
typedef char GuiMovie_off_outroStarted[offsetof(GuiMovie, outroStarted) == 0x101 ? 1 : -1];
typedef char GuiMovie_off_n104[offsetof(GuiMovie, n104) == 0x104 ? 1 : -1];
typedef char GuiMovie_size[sizeof(GuiMovie) == 0x108 ? 1 : -1];
