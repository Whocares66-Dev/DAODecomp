#include <xmmintrin.h>
#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <set>
#include <vector>
#include "CGameObject.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Isolate the independent ABI string and container declarations in these headers.
#define wstring ArrivalWString
#include "ArrivalPoint.h"
#undef wstring
#define wstring LoadingStateWString
#include "GameModeLoadingState.h"
#undef wstring
#define std EffectsStd
#include "SEffectsHolder.h"
#undef std

namespace Gff4 { class BlockRef; }

void* operator new(unsigned int size);

class CResGFF {
public:
    virtual ~CResGFF();
    int GetStruct(void* outStruct, void* structHandle, const char* label);
    int GetList(void* outList, void* structHandle, const char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(void* outStruct, void* list, unsigned int index);
    int ReadFieldINT(void* structHandle, const char* label, int* success, int defaultValue);
};

class ScriptVariableTable {
public:
    char pad[0xD4];
    void ReadFromGff3(CResGFF* gff, void* structRef, int mode, bool b);
    void ReadFromSave(void* saveStruct, int a, bool b);
    int ForScript_GetLocalInt(void* key);
};

class EventListener {
public:
    int unk0[5];
    EventListener();
    int ReadFromGff3(CResGFF* resGff, unsigned int* structRef);
};

class CCModule {
public:
    int GetWaypointIdByTag(const ECBase::ECString* tag);
};

class CCObject {
public:
    void SetPosition(const Math::Vector4f* position, bool force);
    void SetOrientation(const __m128* v);
};

class CCCreature : public CCObject {};
class CCWayPoint : public CCObject {
public:
    char pad0[0x120];
    Math::Vector4f position;
    Math::Vector4f facing;
};

class CameraRig {
public:
    void Update(float dt);
};

class CameraControllerBase {
public:
    virtual ~CameraControllerBase();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SyncZoomToScene();
    virtual void vf18();
    virtual void Update(float dt);
    void SetTarget(unsigned int id);
    char pad0[0x25 - 4];
    unsigned char resetPending;
};

class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
};

class GameModeLoading : public GameMode {
public:
    char pad5C[0x90 - sizeof(GameMode)];
    ArrivalPoint arrivalPoint;
};

class GameModeController {
public:
    char pad0[0x58];
    GameMode** modes;
    char pad1[4];
    CameraControllerBase* cameraController;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    CCModule* GetModule();
    CCWayPoint* GetWayPointById(int id);
    int GetControlledCreatureId();
    CCCreature* GetControlledCreature();
    GameModeLoadingState* GetLoadingData();
};

extern CClientExoApp* g_clientExoApp;

class CResARE : public CResGFF { char pad4[0xB4 - sizeof(CResGFF)]; };

class CCArea : public CGameObject, public CResARE, public SEffectsHolder {
public:
    char padD4[0x180 - 0xD4];
    ECBase::ECString tag;                             // +0x180
    char pad3[0x260 - 0x180 - sizeof(ECBase::ECString)];
    ScriptVariableTable variableTable;                // +0x260
    char pad4[0x3A8 - 0x260 - sizeof(ScriptVariableTable)];
    std::set<int> disabledEvents;                   // +0x3A8
    std::vector<EventListener*> eventListeners;       // +0x3B4
    char pad5[0x6B4 - 0x3B4 - sizeof(std::vector<EventListener*>)];
    int areaId;                                       // +0x6B4

    void ReadFromSave(unsigned int* areStruct, Gff4::BlockRef* save);
    void ReadWaypointList(void* areStruct, void* saveStructPtr);
    void ReadPlaceableList(void* areStruct, void* saveStructPtr);
    void ReadTriggerList(void* areStruct, void* saveStructPtr);
    void ReadCreatureList(void* areStruct, void* saveStructPtr);
    void ReadSoundList(void* areStruct, void* saveStructPtr);
    int ReadStoreList(void* areStruct, void* saveStructPtr);
    int ReadAreaEffectList(void* areStruct, Gff4::BlockRef* saveStructPtr);
};

// FUNCTION: 0x006882C0
void CCArea::ReadFromSave(unsigned int* areStruct, Gff4::BlockRef* save)
{
    unsigned int elem;
    int saveStruct;
    struct { unsigned int handle; char label[16]; } list;

    ScriptVariableTable* vt = &variableTable;
    if (vt != 0) {
        vt->ReadFromGff3(this, areStruct, 1, false);
        vt->ReadFromSave(save, 0, true);
        unsigned int key[2] = {0, 2};
        areaId = vt->ForScript_GetLocalInt(key);
    }

    CResGFF::GetStruct(&saveStruct, areStruct, "EventScripts");
    CResGFF::GetList(&list, &saveStruct, "EnabledEvents");

    int success;
    for (int index = 0; index < (int)CResGFF::GetListCount(&list); ++index) {
        std::set<int>* tree = &disabledEvents;
        CResGFF::GetListElement(&elem, &list, index);
        int eventId = CResGFF::ReadFieldINT(&elem, "EventId", &success, 0);
        std::set<int>::iterator hint = tree->end();
        --hint;
        tree->insert(hint, eventId);
    }

    CResGFF::GetList(&list, &saveStruct, "EventListeners");
    for (int idx = 0; idx < (int)CResGFF::GetListCount(&list); ++idx) {
        std::vector<EventListener*>* listeners = &eventListeners;
        CResGFF::GetListElement(&elem, &list, idx);
        EventListener* listener = new EventListener();
        listener->ReadFromGff3(this, &elem);
        listeners->push_back(listener);
    }

    Gff4::BlockRef* saveStructPtr = save;
    ReadWaypointList(areStruct, saveStructPtr);

    GameModeLoading* mode = static_cast<GameModeLoading*>(g_clientExoApp->gameModeController->modes[9]);
    if (tag == (const ECBase::ECString&)mode->arrivalPoint.areaTag) {
        unsigned tagLength = ((const std::wstring&)mode->arrivalPoint.waypointTag).size();
        Math::Vector4f pos;
        Math::Vector4f orient;
        pos.x = mode->arrivalPoint.position.x;
        pos.y = mode->arrivalPoint.position.y;
        pos.z = mode->arrivalPoint.position.z;
        orient.x = mode->arrivalPoint.facing.x;
        orient.y = mode->arrivalPoint.facing.y;
        orient.z = mode->arrivalPoint.facing.z;
        if (tagLength != 0) {
            int wpId = g_clientExoApp->GetModule()->GetWaypointIdByTag((const ECBase::ECString*)&mode->arrivalPoint.waypointTag);
            CCWayPoint* wp = g_clientExoApp->GetWayPointById(wpId);
            if (wp != 0) {
                *(__m128*)&pos = *(__m128*)&wp->position;
                *(__m128*)&orient = *(__m128*)&wp->facing;
            }
        }
        if (!g_clientExoApp->GetLoadingData()->loadedFromSave) {
            CCCreature* obj = g_clientExoApp->GetControlledCreature();
            if (obj != 0) {
                obj->SetPosition(&pos, false);
                obj->SetOrientation((const __m128*)&orient);
            }
        }
        CameraControllerBase* cam = g_clientExoApp->gameModeController->cameraController;
        cam->SetTarget(g_clientExoApp->GetControlledCreatureId());
        cam->resetPending = 1;
        cam->SyncZoomToScene();
        cam->Update(65505.0f);
        mode->cameraRig->Update(65505.0f);
        saveStructPtr = save;
    }

    ReadPlaceableList(areStruct, saveStructPtr);
    ReadTriggerList(areStruct, saveStructPtr);
    ReadCreatureList(areStruct, saveStructPtr);
    ReadSoundList(areStruct, saveStructPtr);
    ReadStoreList(areStruct, saveStructPtr);
    ReadAreaEffectList(areStruct, saveStructPtr);
    SEffectsHolder::ReadFromSave(0, 0, saveStructPtr);
}

