#include <windows.h>
#include "ResRef.h"
#include <new>
extern "C" unsigned long __stdcall FUN_0041E870();
namespace std {
    class wstring {
        public: char buf[20];
        unsigned size;
        unsigned cap;
        wstring(const char*);
        wstring(const wstring&);
        ~wstring();
        wstring substr(unsigned, unsigned) const;
    };
    template<class T> class vector {
        public: int pad;
        T* first;
        T* last;
        T* end;
        vector(unsigned);
        void _Tidy() throw();
        ~vector(){ ((vector<void*>*)this)->_Tidy();
        } };
}
namespace ECBase {
    class ECString : public std::wstring {
        public: ECString(const char* s):std::wstring(s){} ECString Left(unsigned);
    };
    template<class T> class ECDynArray;
}
namespace SmartData {
    class Attribute {
        public: int pad0[3];
        int unkC;
        int Get();
    };
}
namespace EC {
    class ChunkManager {
        public: void Update();
        int CountPendingRooms();
    };
}
class IAreaLayout {
    public: int CountPendingRooms();
};
class CCPlayer;
class CCArea;
class CCCreature;
class CCParty;
class GameModeData;
class CCObject {
    public: virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual CCArea* GetArea();
    SmartData::Attribute id;
    CCArea* Area();
};
class CCCreature : public CCObject {};
class CDataArrays {
    public: virtual ~CDataArrays();
    virtual bool Equals(const void*);
    virtual bool NotEquals(unsigned);
    int unk4[7];
};
class CScriptEvent : public CDataArrays {
    public: CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned creator;
    unsigned target;
    std::wstring ownScript;
    void* resourceNames;
    void* attachedPointers;
};
class AIMaster {
    public: int AddEventDeltaTime(int,int,unsigned,unsigned,int,CScriptEvent*);
    void Update(unsigned char);
    void UpdateObjects();
};
class WorldMap {
    public: void RefreshPlayerPins();
    bool IsTravelInProgress();
    void RaisePostTransitionEvent();
};
class CCPlayer {
    public: char pad[0x60];
    int playerId;
    CCCreature* GetControlledCreature();
};
class CCParty {
    public: void GatherMemberRooms(std::vector<unsigned int>*,bool);
};
class CCArea : public CCObject {
    public: char pad[0x80-sizeof(CCObject)];
    ResRef resRef;
    char pad2[0x658-0x80-65];
    EC::ChunkManager* chunkManager;
    void RaiseAreaLoadSpecialEvent(CCPlayer*,unsigned char);
    void CreatePoolCreatures();
    void SetSceneActive(bool);
    void SetSoundsAndMusicActive(bool);
    int ApplyEffectsAfterLoad();
    void RoomsSeen(std::vector<unsigned int>*);
};
class CCModule {
    public: char pad[0x49c];
    bool loaded;
    CCArea* CurrentArea();
};
class GameModeController {
    public: char pad[0x58];
    GameModeController** camera;
    void SetGameMode(int,int,GameModeData*);
    void RequestCameraReset();
};
namespace GUI {
    class GUIWorldMap {
        public: char pad[0xbc];
        bool active;
        bool PollTravelDone();
    };
}
class IGUISystem {
    public: virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual GUI::GUIWorldMap* v60(int);
};
class CClientExoApp {
    public: char pad[0xd0];
    CCPlayer* player;
    char pad2[0x114-0xd4];
    GameModeController* controller;
    char pad3[0x158-0x118];
    IGUISystem* gui;
    char pad4[0x1ac-0x15c];
    AIMaster* ai;
    CCModule* GetModule();
    CCParty* GetParty();
    WorldMap* GetWorldMap();
    void SetPaused(bool,bool);
    CCArea* GetControlledCreatureArea();
    bool RunScriptOnControlledCreature(const std::wstring&);
};
extern CClientExoApp* g_clientExoApp;
class OnlineFeatures {
    public: void SendOnlineTelemetry(int,int,std::wstring*,int);
};
class EclipseGame {
    public: char pad[0x144];
    std::wstring cutscene;
    std::wstring stage;
    __forceinline unsigned CutsceneLength() const {
        return cutscene.size;
    } char pad2[0x25c-0x17c];
    int unk25c;
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    void Shutdown();
    std::wstring GetStartupScript();
    void SetStartupScript(std::wstring);
};
extern std::wstring g_emptyString;
class CutscenePlayer {
    public: bool SetStageByTag(void*);
};
class GameModeData { public: virtual void FreeContents(); virtual ~GameModeData(); };
class GameModeCutsceneData : public GameModeData {
    public:
    CutscenePlayer* player;
    static GameModeCutsceneData* Create(void*);
};
class GameModeLoadingState {
public:
    void SetAreaStep(int);
    char pad[0x68];
    unsigned char loadedFromSave;
    char pad2[0xb];
    int areaStep;
};
#include <Eclipse/IGraphics.h>
extern Eclipse::IGraphics* g_graphics;
class GameModeLoading {
    public: virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual bool SetLoadKind(unsigned short);
    char pad[0x130-4];
    GameModeLoadingState* state;
    char pad2[0x144-0x134];
    int field144;
    char pad3[3];
    bool updateLod;
    int screen;
    int field150;
    void RegisterAreaToken();
    void AreaLoadSteps();
};
// Alternate entry point for EclipseGame::Get.
EclipseGame* FUN_00402CA0();

__forceinline void SetAreaEventType(CScriptEvent* event, unsigned char fromSave) {
    event->type = fromSave == 1 ? 0x2b : 0x27;
}


// FUNCTION: 0x006C8EF0
void GameModeLoading::AreaLoadSteps() {
    g_graphics->SetLoadingScreenRendering(false);
    GameModeLoadingState* s = state;
    switch(s->areaStep) {
        case 0: return;
        case 1:
        field144=FUN_0041E870();
        g_clientExoApp->GetWorldMap()->RefreshPlayerPins();
        RegisterAreaToken();
        g_clientExoApp->controller->SetGameMode(0,1,0);
        g_clientExoApp->controller->camera[0]->RequestCameraReset();
        s->SetAreaStep(2);
        break;
        case 2: {
            WorldMap* map;
            if(screen==16 && (map=g_clientExoApp->GetWorldMap()) && map->IsTravelInProgress()) map->RaisePostTransitionEvent();
            s->SetAreaStep(3);
            break;
        }
        case 3: {
            CCPlayer* p;
            CCCreature* c;
            CCArea* a;
            if(!FUN_00402CA0()->cutscene.size && (p=g_clientExoApp->player) && (c=p->GetControlledCreature()) && (a=c->Area())) a->RaiseAreaLoadSpecialEvent(p,s->loadedFromSave);
            s->SetAreaStep(4);
            break;
        }
        case 4: {
            CCPlayer* p = g_clientExoApp->player;
            CCCreature* c = 0;
            AIMaster* ai = 0;
            if (p) { c = p->GetControlledCreature(); ai = g_clientExoApp->ai; }
            if (ai && c && c->GetArea()) {

                CScriptEvent* e=new CScriptEvent;
                e->type=s->loadedFromSave==1?0x2a:0x26;
                e->creator=c->id.Get();
                CCArea* owner=c->GetArea();
                g_clientExoApp->ai->AddEventDeltaTime(0,0,g_clientExoApp->player->playerId,owner->id.Get(),10,e);
                g_clientExoApp->ai->Update(0);

            }
            s->SetAreaStep(5);
            break;
        }
        case 5: {
            if(g_clientExoApp->ai && FUN_00402CA0()->cutscene.size == 0) {
                g_clientExoApp->ai->UpdateObjects();
                g_clientExoApp->ai->Update(0);
                CCArea* a=g_clientExoApp->GetControlledCreatureArea();
                if(a) a->CreatePoolCreatures();
            } s->SetAreaStep(6);
            break;
        }
        case 6: {
            updateLod=true;
            CCArea* a=g_clientExoApp->GetModule()->CurrentArea();
            a->chunkManager->Update();
            if(((IAreaLayout*)a->chunkManager)->CountPendingRooms()>0) {
                g_clientExoApp->SetPaused(true,false);
                break;
            } g_clientExoApp->SetPaused(false,false);
            s->SetAreaStep(7);
        }
        case 7: {
            if(screen==16) {
                GUI::GUIWorldMap* m=g_clientExoApp->gui->v60(16);
                if(m->active && !m->PollTravelDone()) {
                    g_clientExoApp->SetPaused(true,false);
                    break;
                } g_clientExoApp->SetPaused(false,false);
            } s->SetAreaStep(8);
        }
        case 8: {
            CCCreature* c;
            CCPlayer* p=g_clientExoApp->player;
            if(p && (c=p->GetControlledCreature(),g_clientExoApp->ai) && c && c->GetArea()) {
                CScriptEvent* e=new CScriptEvent;
                SetAreaEventType(e, s->loadedFromSave);
                e->creator=c->id.Get();
                CCArea* owner=c->GetArea();
                int ownerId=owner->id.Get();
                CCPlayer* player=g_clientExoApp->player;
                int playerId=player->playerId;
                g_clientExoApp->ai->AddEventDeltaTime(0,0,playerId,ownerId,10,e);
                g_clientExoApp->ai->Update(0);
            }
            g_clientExoApp->GetModule()->loaded=true;
            SetLoadKind(1);
            CCArea* a=g_clientExoApp->GetModule()->CurrentArea();
            if(a) {
                a->SetSceneActive(true);
                a->SetSoundsAndMusicActive(true);
                a->ApplyEffectsAfterLoad();
            }
            if(FUN_00402CA0()->GetStartupScript().size > 0) {
                if(!g_clientExoApp->RunScriptOnControlledCreature(FUN_00402CA0()->GetStartupScript())) FUN_00402CA0()->Shutdown();
                FUN_00402CA0()->SetStartupScript(g_emptyString);
            }
            if(a && g_clientExoApp->GetParty()) {
                std::vector<unsigned int> rooms(0);
                g_clientExoApp->GetParty()->GatherMemberRooms(&rooms,true);
                a->RoomsSeen(&rooms);
            }
            if(FUN_00402CA0()->CutsceneLength() > 0) {
                GameModeCutsceneData* d=GameModeCutsceneData::Create(&FUN_00402CA0()->cutscene);
                if(d) {
                    if(FUN_00402CA0()->stage.size > 0 && d->player) d->player->SetStageByTag(&FUN_00402CA0()->stage);
                    g_clientExoApp->controller->SetGameMode(5,1,d);
                } }
            if(EclipseGame::Get()) {
                ResRef r=a->resRef;
                ECBase::ECString name(r.ToCString());
                ECBase::ECString left=name.Left(15);
                std::wstring right=name.substr(15,-1);
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45,0x4d415241,&left,0);
                if(right.size) EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45,0x4d415242,&right,0);
            }
            FUN_00402CA0()->unk25c=0;
            field150=FUN_0041E870();
            break;
        }
    }
}

