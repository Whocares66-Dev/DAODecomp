#include <intrin.h>
namespace Graphics {
class ISceneInstance {
public:
    char pad0[0x68];
    unsigned int focusObject;
    void SetFocusObject(unsigned int object);
};
}

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            T* result = first; _ReadWriteBarrier(); result += i; return *result;
        }
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCArea {
public:
    char pad0[0x404];
    ECBase::ECDynArray<unsigned int> soundObjectIds;
    char pad1[0x62c - 0x414];
    Graphics::ISceneInstance* scene;
    int RoomAt(void* point);
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual int ReturnZero_40();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void NoOp_4_160(float);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CutscenePlayer {
public:
    bool Update(float dt);
};

class CameraRig {
public:
    char pad0[0x70];
    int finalPosition[3];
};

class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    void Update(float dt);
};

class GameModeCutscene : public GameMode {
public:
    char pad1[0xd0 - 0x5c];
    CutscenePlayer* player;
    void MarkFinished();
    void Update(float dt);
};

// FUNCTION: 0x00692C60
void GameModeCutscene::Update(float dt)
{
    if (player != 0) {
        if (player->Update(dt)) {
            if (cameraRig != 0) {
                CCArea* area = g_clientExoApp->GetModule()->CurrentArea();
                if (area != 0) {
                    Graphics::ISceneInstance* scene = area->scene;
                    unsigned int focus = scene->focusObject;
                    unsigned int obj = (unsigned int)area->RoomAt(&cameraRig->finalPosition);
                    if (focus != obj) {
                        scene->SetFocusObject(obj);
                    }
                    unsigned int count = area->soundObjectIds.size();
                    unsigned int i = 0;
                    if (i < count) {
                        do {
                            unsigned int* q = &area->soundObjectIds[i];
                            CCObject* o = g_clientExoApp->GetObjectById(*q);
                            if (o != 0 && o->ReturnZero_40() != 0) {
                                o->NoOp_4_160(dt);
                            }
                            ++i;
                        } while (i < count);
                    }
                }
            }
        } else {
            MarkFinished();
            GameMode::Update(dt);
            return;
        }
    }
    GameMode::Update(dt);
}

