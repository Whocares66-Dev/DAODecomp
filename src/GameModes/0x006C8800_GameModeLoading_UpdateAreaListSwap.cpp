#include <Eclipse/IGraphics.h>

extern "C" unsigned long __stdcall GetTickCount();
namespace std {
    class wstring {
        public:
            int pad;
        union {
            wchar_t buf[8];
            wchar_t* ptr;
        } storage;
        unsigned size, capacity;
        wstring();
        wstring(const wchar_t*);
        wstring(const wstring&);
        ~wstring();
        wstring& operator = (const wstring&);
        unsigned find(wchar_t, unsigned) const;
    };
    template<class T> class vector {
        public:
            unsigned size();
    };
}
namespace ECBase {
    class ECString : public std::wstring {
        public:
        ECString() {}
        ECString(const wchar_t* s) : std::wstring(s) {}
        ECString(const ECString& s) : std::wstring(s) {}
        ECString Left(unsigned);
        ECString FUN_004C3510(long);
        ECString& operator = (const ECString& s) {
            std::wstring::operator = (s);
            return *this;
        }
        ECString* Assign(const wchar_t*);
        static void __cdecl Format(void*, const wchar_t*, ...);
    };
    template<class T> class ECDynArray : public std::vector<T> {
        public:
            T* VectorAt(unsigned);
        unsigned GetCount();
    };
}
class EclipseGame;
// Separate entry point that jumps to EclipseGame::Get.
EclipseGame* FUN_00402CA0();
namespace Stub {
    bool ReturnFalse();
}
class ECLog {
    public:
        static void __cdecl Log(void*, const wchar_t*, int, unsigned short, const wchar_t*, ...);
};
class EngineServices {
    public:
        static int Get();
    static void* GetLog();
};
class OnlineFeatures {
    public:
        void SendOnlineTelemetry(int, int, void*, int);
};
class GameClock {
    public:
        virtual void vf0();
    virtual void vf4();
    virtual float GetDelta();
};
class EclipseGame {
    public:
        char p0[0xb4];
    GameClock* clock;
    char p1[0x25c-0xb8];
    int frames;
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    __forceinline GameClock* GetClock() { return clock; }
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
    virtual void vf16();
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
    virtual bool ReturnFalse();
};
class CCArea {
    public:
        char p0[0x180];
    ECBase::ECString tag;
    char p1[0x234-0x19c];
    int loadingFromSave;
    char p2[0x690-0x238];
    ECBase::ECDynArray<unsigned> objectIds;
    __forceinline ECBase::ECDynArray<unsigned>& GetObjectIds() { return objectIds; }
};
class CSAreaList {
    public:
        struct Entry {
    };
    ECBase::ECDynArray<Entry> entries;
    void PrepareSaveStructs();
    int WriteNextAreaToSave();
    int ReadAreas(int);
    int LoadAreas();
    CCArea* GetAreaByIndex(int);
};
class ArrivalPoint {
    public:
        int pad0[0x44/4];
    ECBase::ECString areaTag;
    int pad60[0x40/4];
};
class CCModule {
    public:
        char p[0x2cc];
    CSAreaList* areaList;
    __forceinline CSAreaList* GetAreaList() { return areaList; }
    void DropAreaList();
    void CreateAreaList(ArrivalPoint*);
    void RestoreStateOnAreas();
    CCArea* CurrentArea();
};
class SaveGame {
    public:
        bool IsFileValid();
};
class AIMaster {
    public:
        void Update(unsigned char);
};
class CameraControllerExplore {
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
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void SendCameraTelemetry();
};
class GameModeController {
    public:
        char p[0x60];
    CameraControllerExplore* cameraController;
};
class RIMTree;
class RIMTreeManager {
    public:
        int pad0[2];
    RIMTree* rootTree;
    bool Update(float);
};
class ModuleResourceManager : public RIMTreeManager {
    public:
        bool SetCurrentTree(const std::wstring&);
};
class CClientExoApp {
    public:
        char p0[0xc0];
    ModuleResourceManager* moduleResourceManager;
    char p1[0x114-0xc4];
    GameModeController* gameModeController;
    char p2[0x14c-0x118];
    SaveGame* saveGame;
    char p3[0x1ac-0x150];
    AIMaster* aiMaster;
    CCModule* GetModule();
    CCObject* GetObjectById(unsigned);
    void SetPaused(bool, bool);
};
extern CClientExoApp* g_clientExoApp;
extern Eclipse::IGraphics* g_graphics;
class SoundManager {
    public:
        static SoundManager* Get();
    void SyncProjects();
};
class GameModeLoadingState {
    public:
        void SetListSwapStep(int);
    void SetAreaStep(int);
    int failCode;
    char p[0x68];
    int listSwapStep;
    __forceinline int GetFailCode() const { return failCode; }
    __forceinline int GetListSwapStep() const { return listSwapStep; }
};
class GameModeLoading {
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
    virtual bool SetLoadKind(unsigned short);
    char p0[0x90-4];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState* state;
    int field134, field138, field13c, field140, field144;
    char p1[2];
    bool saveFailed;
    char p2[5];
    unsigned field150;
    void UpdateAreaListSwap();
    void RemovePartyFromArea();
    void NotifyGuiLoadStarted();
    void FailLoad(int);
    void ReleaseGraphicsCaches();
    void SwitchToArrivalArea();
    bool IsAnyObjectLoading();
    void PlaceParty();
};
// FUNCTION: 0x006C8800
void GameModeLoading::UpdateAreaListSwap() {
    GameModeLoadingState* loadingState = state;
    if (loadingState->GetFailCode()) return;
    switch (loadingState->GetListSwapStep()) {
        case 0: goto done;
        case 1: {
            if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x5af, 0x16, L"Area List Swap - Start");
            field13c = 4;
            field140 = GetTickCount();
            if (!g_clientExoApp->saveGame) break;
            EclipseGame* game = FUN_00402CA0();
            int frames = game->frames;
            game->frames = 0;
            unsigned elapsed = GetTickCount()-field150;
            float fps = frames/((float)elapsed/1000.0);
            if (EclipseGame::Get()) {
                std::wstring text;
                ECBase::ECString::Format(&text, L"%f", fps);
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'HFMR', &text, 0);
            }
            if (EclipseGame::Get()) {
                int count = 0;
                CCArea* area = g_clientExoApp->GetModule()->CurrentArea();
                if (area) {
                    ECBase::ECDynArray<unsigned>* ids = &g_clientExoApp->GetModule()->CurrentArea()->GetObjectIds();
                    unsigned i = 0;
                    for (; i < ids->size(); ++i) {
                        CClientExoApp* app = g_clientExoApp;
                        CCObject* obj = app->GetObjectById(*ids->VectorAt(i));
                        if (obj) count += obj->ReturnFalse();
                    }
                    ECBase::ECString text(area->tag);
                    text = text.Left(text.find(L'_', 0)+1).FUN_004C3510(count);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'INLT', &text, 0);
                }
            }
            CameraControllerExplore* camera = g_clientExoApp->gameModeController->cameraController;
            if (camera) camera->SendCameraTelemetry();
            RemovePartyFromArea();
            AIMaster* ai = g_clientExoApp->aiMaster;
            if (ai) ai->Update(0);
            g_clientExoApp->SetPaused(true, false);
            NotifyGuiLoadStarted();
            loadingState->SetListSwapStep(2);
            break;
        }
        case 2: g_graphics->SetLoadingScreenRendering(true);
        loadingState->SetListSwapStep(3);
        break;
        case 3: if (!g_clientExoApp->saveGame->IsFileValid() && !saveFailed) saveFailed = true;
        {
            CSAreaList* list = g_clientExoApp->GetModule()->GetAreaList();
            if (list) list->PrepareSaveStructs();
        } loadingState->SetListSwapStep(4);
        break;
        case 4: {
            CSAreaList* list = g_clientExoApp->GetModule()->GetAreaList();
            if (!list || !list->WriteNextAreaToSave()) {
                if (!g_clientExoApp->saveGame->IsFileValid() && !saveFailed) saveFailed = true;
                loadingState->SetListSwapStep(5);
            } break;
        }
        case 5: g_clientExoApp->GetModule()->DropAreaList();
        SoundManager::Get()->SyncProjects();
        loadingState->SetListSwapStep(6);
        break;
        case 6: g_clientExoApp->GetModule()->CreateAreaList(&arrivalPoint);
        if (!g_clientExoApp->GetModule()->GetAreaList()->ReadAreas(1)) {
            g_clientExoApp->GetModule()->DropAreaList();
            FailLoad(0x12);
        } else {
            loadingState->SetListSwapStep(7);
            ReleaseGraphicsCaches();
        } break;
        case 7: {
            ModuleResourceManager* m = g_clientExoApp->moduleResourceManager;
            if (m->rootTree) {
                m->SetCurrentTree(ECBase::ECString(arrivalPoint.areaTag.capacity >= 8 ? arrivalPoint.areaTag.storage.ptr : arrivalPoint.areaTag.storage.buf));
                loadingState->SetListSwapStep(8);
            } else goto resetStep;
            break;
        }
        case 8: {
            ModuleResourceManager* m = g_clientExoApp->moduleResourceManager;
            if (m->rootTree) {
                float seconds = FUN_00402CA0()->GetClock()->GetDelta();
                if (m->Update(seconds) == true) loadingState->SetListSwapStep(9);
            } else goto resetStep;
            break;
        }
        resetStep: loadingState->SetListSwapStep(0); break;
        case 9: {
            int result = g_clientExoApp->GetModule()->GetAreaList()->LoadAreas();
            switch (result) {
                case 0: break;
                case 1: loadingState->SetListSwapStep(10);
                break;
                default: FailLoad(result);
            } break;
        }
        case 10: SwitchToArrivalArea();
        loadingState->SetListSwapStep(11);
        break;
        case 11: if (!IsAnyObjectLoading()) {
            g_clientExoApp->GetModule()->RestoreStateOnAreas();
            loadingState->SetListSwapStep(12);
        } break;
        case 12: {
            CSAreaList* list = g_clientExoApp->GetModule()->GetAreaList();
            int count = list->entries.GetCount();
            int i = 0;
            for (; i < count; ++i) {
                CCArea* a = list->GetAreaByIndex(i);
                if (a) a->loadingFromSave = 0;
            } loadingState->SetListSwapStep(13);
            break;
        }
        case 13: PlaceParty();
        loadingState->SetListSwapStep(14);
        break;
        case 14: g_clientExoApp->SetPaused(false, false);
        arrivalPoint.areaTag.Assign(L"");
        loadingState->SetAreaStep(1);
        SetLoadKind(6);
        if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x6e3, 0x16, L"Area List Swap - End");
        break;
    }
    done:;
}
