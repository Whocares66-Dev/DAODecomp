// Candidate for 0x00640C60 GameModeController::TakeRequest.

namespace std {
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* cap;
    bool VectorEmpty_Shift4();
    T* back();
};
}

class GameModeRequestData {
public:
    virtual void vf00();
    virtual ~GameModeRequestData();
};

struct GameModeRequest {
    int mode;
    int filedInMode;
    int force;
    GameModeRequestData* data;
};

class GameMode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual bool AcceptData(GameModeRequestData* data);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool TakesData();
    virtual bool IsBaseMode();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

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
    virtual void* GetClassInfo();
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
    std::vector<GameModeRequest> requestQueue;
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
            std::vector<GameModeRequest>* queue = &requestQueue;
            bool empty = queue->VectorEmpty_Shift4();
            *fromQueue = !empty;
            if (*fromQueue) {
                GameModeRequest* b = queue->back();
                out->mode = b->mode;
                out->filedInMode = b->filedInMode;
                out->force = b->force;
                out->data = b->data;
                if (queue->first != 0 && (unsigned)(((int)queue->last - (int)queue->first) >> 4) > 0) {
                    queue->last = queue->last - 1;
                }
            } else {
                out->mode = baseRequest.mode;
                out->filedInMode = baseRequest.filedInMode;
                out->force = baseRequest.force;
                out->data = baseRequest.data;
            }
            if (out->force != 0 || currentMode != out->mode) {
                *taken = true;
                break;
            }
            if (!*fromQueue) break;
            if (out->data != 0) {
                out->data->vf00();
                if (out->data != 0) {
                    delete out->data;
                    out->data = 0;
                }
            }
        }
        if (!*taken) goto fail;

        {
            bool ret = true;
            if (out->mode == -1) {
                if (out->data == 0) return true;
                out->data->vf00();
                if (out->data != 0) {
                    delete out->data;
                    out->data = 0;
                }
                return true;
            }
            GameMode* m = modes[out->mode];
            bool takes = m->TakesData();
            if (takes) {
                if (out->data == 0) goto fail;
                m = modes[out->mode];
                ret = m->AcceptData(out->data);
                if (!*fromQueue) ret = true;
            }
            if (out->data != 0) {
                delete out->data;
                out->data = 0;
            }
            if (ret) return true;
        }
    } while (true);
fail:
    return false;
}




