// Candidate for 0x00640C60 GameModeController::TakeRequest.
#include "GameModeRequest.h"
#include "Messages/MessageObserver.h"
// The standalone headers describe older, incompatible versions of the bases.
// Keep these declarations separate from the bases bundled with MessageObserver.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
namespace StandaloneObserver {
#include "Messages/Observer.h"
}

template<> std::vector<GameModeRequest>::reference std::vector<GameModeRequest>::back();

class RequestQueue : public std::vector<GameModeRequest> {
public:
    using std::vector<GameModeRequest>::_Myfirst;
    using std::vector<GameModeRequest>::_Mylast;
    bool VectorEmpty_Shift4();
};

class GameMode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual bool AcceptData(GameModeData* data);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool TakesData();
    virtual bool IsBaseMode();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
};

namespace SmartData {
class AttrSub1 {
public:
    virtual ~AttrSub1() {}
};
class AttrSub2 {
public:
    virtual ~AttrSub2() {}
};
class AttrBase : public AttrSub1, public AttrSub2 {
public:
    char pad[0x3c - 8];
};
class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
    SmartObject(const SmartObject& other);
};
}

class CameraRig;
class CameraControllerExplore;

class GameModeController : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    GameMode** modes;
    CameraRig* cameraRig;
    CameraControllerExplore* cameraController;
    int currentModeAttribute[4];
    GameMode* currentModeObject;
    int currentMode;
    int requestedFromMode;
    int requestForce;
    int clearedAtSwitch;
    int previousMode;
    GameModeRequest baseRequest;
    RequestQueue requestQueue;
    int field_0xAC;
    char roofPad[0xd8 - 0xb0];

    bool TakeRequest(GameModeRequest* out, bool* taken, bool* fromQueue);
};

// FUNCTION: 0x00640C60
bool GameModeController::TakeRequest(GameModeRequest* out, bool* taken, bool* fromQueue)
{
    do {
        *taken = false;
        *fromQueue = false;
        while (currentModeObject == 0 || (*(GameMode* volatile*)&currentModeObject)->IsBaseMode() || (*(GameMode* volatile*)&currentModeObject)->IsFinished() ||
               ((*(GameMode* volatile*)&currentModeObject)->IsInterruptible() && !requestQueue.VectorEmpty_Shift4())) {
            RequestQueue* queue = &requestQueue;
            bool empty = queue->VectorEmpty_Shift4();
            *fromQueue = !empty;
            if (*fromQueue) {
                GameModeRequest* b = &queue->back();
                ((int*)out->unk0)[0] = ((int*)b->unk0)[0];
                ((int*)out->unk0)[1] = ((int*)b->unk0)[1];
                ((int*)out->unk0)[2] = ((int*)b->unk0)[2];
                out->data = b->data;
                if (queue->_Myfirst != 0 && (unsigned)(((int)queue->_Mylast - (int)queue->_Myfirst) >> 4) > 0) {
                    queue->_Mylast = queue->_Mylast - 1;
                }
            } else {
                ((int*)out->unk0)[0] = ((int*)baseRequest.unk0)[0];
                ((int*)out->unk0)[1] = ((int*)baseRequest.unk0)[1];
                ((int*)out->unk0)[2] = ((int*)baseRequest.unk0)[2];
                out->data = baseRequest.data;
            }
            if (((int*)out->unk0)[2] != 0 || currentMode != ((int*)out->unk0)[0]) {
                *taken = true;
                break;
            }
            if (!*fromQueue) break;
            if (out->data != 0) {
                out->data->Slot0();
                if (out->data != 0) {
                    out->data->Slot1(1);
                    out->data = 0;
                }
            }
        }
        if (!*taken) goto fail;

        {
            bool ret = true;
            if (((int*)out->unk0)[0] == -1) {
                if (out->data == 0) return true;
                out->data->Slot0();
                if (out->data != 0) {
                    out->data->Slot1(1);
                    out->data = 0;
                }
                return true;
            }
            GameMode* m = modes[((int*)out->unk0)[0]];
            bool takes = m->TakesData();
            if (takes) {
                if (out->data == 0) goto fail;
                m = modes[((int*)out->unk0)[0]];
                ret = m->AcceptData(out->data);
                if (!*fromQueue) ret = true;
            }
            if (out->data != 0) {
                out->data->Slot1(1);
                out->data = 0;
            }
            if (ret) return true;
        }
    } while (true);
fail:
    return false;
}
