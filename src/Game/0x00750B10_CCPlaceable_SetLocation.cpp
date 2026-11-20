class CCArea;
class CScriptEvent;
class AIMaster;


namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0[4];
};
}

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    int unk20;
    char pad1[0x50 - 0x24];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    void AddToStaticObjectList(unsigned int id);
    void RegisterDoorBetweenRooms(unsigned int doorId, unsigned int roomA, unsigned int roomB);
};

class PlaceableStateTable {
public:
    unsigned int GetBlockVis(int state);
    char pad0[0x20];
    int stateCount;
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char param_1);
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation();
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int animId);
    virtual void MarkEffectsDirty();
    virtual void SetControllerInteractionCount();
    virtual int CreateVisualForEffect(void* effect);
    virtual void CreateVisual();
    virtual void RemoveVfx(int handle, int immediate);
    virtual void ApplyCameraShake(void* effect);
    virtual void SetAnimationPaused();
    virtual void ApplyDeathEffect();
    virtual void RemoveDeathEffects();
    virtual void SetMovementSpeedMultiplier(float value);
    virtual void SetFadeScale(float value);
    virtual void* GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual unsigned char IsActive();
};

class CCObject {
public:
    virtual ~CCObject();
    SmartData::Attribute attr4;
    char pad0[0x70 - 0x14];
    int IsEventEnabled(unsigned int key);
    void SetLocation(CCArea* area, void* position, int flag);
    void UpdateRoom();
};

class CCPlaceable : public CCObject {
public:
    SEffectsHolder effects;
    char pad1[0x610 - 0x74];
    unsigned char usesOwnRoom;
    char pad2[0x654 - 0x611];
    PlaceableStateTable* stateTable;
    unsigned short state;
    char pad3[0x6A8 - 0x65A];
    int roomId1;
    int roomId2;
    char pad4[0x6D0 - 0x6B0];
    int spawnHandled;
    void SetLocation(CCArea* area, void* position, int flag);
    void ApplyWalkPatch(unsigned short param_1, int param_2);
};

typedef void (__thiscall *VoidIntFn)(void* self, int a);
typedef void (__thiscall *VoidIntIntFn)(void* self, int a, int b);

// FUNCTION: 0x00750B10
void CCPlaceable::SetLocation(CCArea* area, void* position, int flag)
{
    if (area != 0) {
        int handled = spawnHandled;
        if (handled == 0 && IsEventEnabled(3) == 1) {
            CScriptEvent* a6 = new CScriptEvent();
            a6->unk20 = 3;
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, attr4.Get(), attr4.Get(), 10, (int)a6);
        }
        spawnHandled = 1;
        unsigned int uVar6 = attr4.Get();
        area->AddToStaticObjectList(uVar6);
        if (stateTable != 0) {
            int i = 0;
            for (; i < stateTable->stateCount; i++) {
                uVar6 = stateTable->GetBlockVis(i);
                if (uVar6 != 0) {
                    if ((roomId1 != -1 || roomId2 != -1) && roomId1 != roomId2) {
                        area->RegisterDoorBetweenRooms(attr4.Get(), roomId1, roomId2);
                        usesOwnRoom = 0;
                        void* pCVar1 = effects.GetAnimation();
                        int iVar5 = (int)pCVar1;
                        if (iVar5 != 0) {
                            int* piVar2 = *(int**)(*(int*)(iVar5 + 0x18) + 4);
                            if (piVar2 != 0) {
                                ((VoidIntFn)(*(void***)piVar2)[0x9c / 4])(piVar2, 0x100000);
                                ((VoidIntIntFn)(*(void***)piVar2)[0x174 / 4])(piVar2, roomId1, roomId2);
                            }
                        }
                    }
                    break;
                }
            }
        }
    }
    CCObject::SetLocation(area, position, flag);
    unsigned char uVar4 = effects.IsActive();
    if (uVar4 != 0) {
        ApplyWalkPatch(state, 0);
    }
    UpdateRoom();
}
