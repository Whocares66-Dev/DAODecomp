extern "C" void __cdecl _invalid_parameter_noinfo();
struct TypeInfo { int unk0; int unk4; };
#include "GameModeData.h"
struct GameModeRequest {
    int mode;
    struct Details {
        int filedInMode;
        int force;
        GameModeData* data;
    } details;
};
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
// FUNCTION: 0x006414A0
void GameModeController::SetGameMode(int mode, int force, GameModeData* data) {
    GameModeRequest request;
    const int activeMode = static_cast<const volatile int&>(mode);
    const int savedMode = mode;
    request.mode = savedMode;
    request.details.filedInMode = GetGameMode();
    request.details.force = force;
    request.details.data = data;
    if (activeMode != -1 && !modes[activeMode]->IsBaseMode()) {
        if (activeMode == 9) {
            int type = ((TypeInfo*)data->vf14())->unk4;
            if (type == 4 || type == 5 || type == 7) {
                unsigned count = requestQueue.size();
                for (unsigned i = 0; i < count; ++i) {
                    if (requestQueue[i].mode == 9) {
                        int queuedType = ((TypeInfo*)requestQueue[i].details.data->vf14())->unk4;
                        if (queuedType == 4 || queuedType == 5 || queuedType == 7) {
                            GameModeRequest& old = requestQueue[i];
                            if (old.details.data) {
                                old.details.data->FreeContents();
                                if (old.details.data) {
                                    delete old.details.data;
                                    old.details.data = 0;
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
    GameModeRequest updated = { savedMode, request.details };
    baseRequest = updated;
    if (baseRequest.details.data) {
        baseRequest.details.data->FreeContents();
        if (baseRequest.details.data) {
            delete baseRequest.details.data;
            baseRequest.details.data = 0;
        }
    }
    if (activeMode != -1 && modes[activeMode]->disablesSaving) {
        SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 0;
        proxy->PublishSavingEnabled();
    }
}
