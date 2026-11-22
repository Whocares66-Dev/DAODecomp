extern "C" void __cdecl _invalid_parameter_noinfo();
struct TypeInfo { int unk0; int unk4; };
#include "GameModeRequest.h"
namespace std {
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* end;
    static T s_default;
    unsigned size() const { if (!first) return 0; return last-first; }
    T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
class GameMode {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual bool IsBaseMode();
    char pad4[0x64]; char disablesSaving;
};
class SaveLoadProxy { public: char pad0[0x58]; char savingAllowed; void PublishSavingEnabled(); };
class CClientExoApp { public: char pad0[0x150]; SaveLoadProxy* saveLoadProxy; };
extern CClientExoApp* g_clientExoApp;
class GameModeController {
public:
    char pad0[0x58]; GameMode** modes; char pad5C[0x30]; GameModeRequest baseRequest; std::vector<GameModeRequest> requestQueue;
    int GetGameMode();
    void InsertRequest(GameModeRequest*, int);
    void SetGameMode(int mode, int force, GameModeData* data);
};
// The request header declares only the first two data slots.
typedef int (__thiscall *GetDataType)(GameModeData*);
__forceinline int GetType(GameModeData* data) { return (*(GetDataType**)data)[5](data); }
// FUNCTION: 0x006414A0
void GameModeController::SetGameMode(int mode, int force, GameModeData* data) {
    // Word storage avoids introducing a /GS cookie for the header's opaque char array.
    struct Words { int a, b, c, d; } requestStorage;
    GameModeRequest& request = reinterpret_cast<GameModeRequest&>(requestStorage);
    const int activeMode = static_cast<const volatile int&>(mode);
    const int savedMode = mode;
    *(int*)request.unk0 = savedMode;
    *(int*)(request.unk0 + 4) = GetGameMode();
    *(int*)(request.unk0 + 8) = force;
    request.data = data;
    if (activeMode != -1 && !modes[activeMode]->IsBaseMode()) {
        if (activeMode == 9) {
            int type = ((TypeInfo*)GetType(data))->unk4;
            if (type == 4 || type == 5 || type == 7) {
                unsigned count = requestQueue.size();
                for (unsigned i = 0; i < count; ++i) {
                    if (*(int*)requestQueue[i].unk0 == 9) {
                        int queuedType = ((TypeInfo*)GetType(requestQueue[i].data))->unk4;
                        if (queuedType == 4 || queuedType == 5 || queuedType == 7) {
                            GameModeRequest& old = requestQueue[i];
                            if (old.data) {
                                old.data->Slot0();
                                if (old.data) {
                                    old.data->Slot1(1);
                                    old.data = 0;
                                }
                            }
                            GameModeRequest* __restrict destination = &requestQueue[i];
                            *destination = request;
                            return;
                        }
                    }
                }
            }
        }
        ((GameModeController*)&requestQueue)->InsertRequest(&request, 0);
        return;
    }
    Words updatedStorage;
    GameModeRequest& updated = reinterpret_cast<GameModeRequest&>(updatedStorage);
    *(int*)updated.unk0 = savedMode;
    *(int*)(updated.unk0 + 4) = *(int*)(request.unk0 + 4);
    *(int*)(updated.unk0 + 8) = *(int*)(request.unk0 + 8);
    updated.data = request.data;
    baseRequest = updated;
    if (baseRequest.data) {
        baseRequest.data->Slot0();
        if (baseRequest.data) {
            baseRequest.data->Slot1(1);
            baseRequest.data = 0;
        }
    }
    if (activeMode != -1 && modes[activeMode]->disablesSaving) {
        SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 0;
        proxy->PublishSavingEnabled();
    }
}
