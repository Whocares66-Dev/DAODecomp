namespace std {
template<class T> class vector {
public:
    struct iterator {
        vector* owner;
        T* current;
    };

    iterator insert(iterator where, const T& value);

    __declspec(noinline) void push_back(const T& value) {
        if (last != limit) {
            *last++ = value;
        } else {
            iterator end = {this, last};
            const T saved = value;
            insert(end, saved);
        }
    }

private:
    void* allocatorData;
    T* first;
    T* last;
    T* limit;
};
}

#include "CGameObject.h"
#include "CItem.h"

class CCCreature;
class Vec4f;
class CCArea;
class SubActionProgress;

class CCObject : public CGameObject {
public:
    virtual void GetStrikePoint(float *out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature *other, Vec4f *param_2);
    virtual void LoadFromStruct(void*gff4Struct);
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float *out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual int GetArea();
    virtual void RequestAILevelUpdate(int ignored);
    virtual unsigned char IsInChunkedArea();
    virtual void UpdateControlledRoom();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual int GetAnimBaseField_0xBC();
    virtual bool OnAnimationEvent(void*event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void * GetObjectById(unsigned int objectId);
    virtual void EventHandler(int event, int a, void*data, int b, int c);
    virtual unsigned char OnAnimEventAnimationDone(void*eventRecord);
    virtual bool FadeOutFinishedAnimation(void*event);
    virtual unsigned char OnAnimEventBlendStart(void*eventRecord);
    virtual void PlayImpactSound(int weaponMaterial, int eventId);
    virtual unsigned char RaiseProjectileLaunched(void*eventRecord);
    virtual unsigned char OnAnimEventDetonateEmitter(void*eventRecord);
    virtual unsigned char OnAnimEventGameSpeed(void*eventRecord);
    virtual unsigned char OnAnimEventVFXInstant(void*eventRecord);
    virtual void OnCommandStarted(int commandType);
    virtual void OnAnimEventProjectileLoad();
    virtual void ConsumeAmmunition();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    virtual void RemoveFromArea();
    virtual short GetAction(unsigned int param_1);
    virtual void AddToScene(void*scene);
    virtual void ResetVisualState();
    virtual /*?*/ void GetModelObject(/* signature not read: see the disassembly */);
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual /*?*/ void MoveTo(/* signature not read: see the disassembly */);
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual /*?*/ void GetMaxHealth(/* signature not read: see the disassembly */);
    virtual void SetMaxHealth(int value);
    virtual /*?*/ void ForScript_SetLocName(/* signature not read: see the disassembly */);
    virtual void SetShownInRoom(unsigned char on);
    virtual unsigned char GetShownInRoom();
    virtual /*?*/ void SetVisible(/* signature not read: see the disassembly */);
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void SetModelLodMask(unsigned int mask);
    virtual void UpdateModelLoads();
    virtual void SetAILevel(int level);
    virtual void UpdateAILevel();
    virtual int RestoreState();
    virtual int Update();
    virtual int AIUpdate(float arg);
    virtual void ForScript_SetPlot(unsigned char p);
    virtual bool IsImmortal();
    virtual void ForScript_Engine_SetImmortal(int param_1);
    virtual void ForScript_SetGroupId(int param_1);
    virtual SubActionProgress * GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual int ContainsPoint(void* point);
    virtual void SetPlotDestination(bool value);
    virtual void SetPlotGiver(bool flag);
    virtual void UpdatePlotMarker();
    virtual bool GetObjectInteractive();
    virtual bool vf194();
    virtual void ForScript_DestroyObject(int param_1);
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual bool IsRoomInView();
    virtual void UpdateInteractionMarker(bool force, int unused);
    virtual void SetHighlighted(bool value);
    virtual float GetHeight(int a);
    virtual void SetMouseOver(bool value);
    virtual void SetGlow(int param_1);
    virtual void AppendModelObjects(void*outVector);
    char pad[0x440 - sizeof(CGameObject)];
};

class CCItem : public CCObject, public CItem {
public:
    virtual bool LoadTemplate(void* resref, bool flag, void* tagInfo);
    virtual int LoadModel(void* modelName, int unused);
    virtual void ReleaseAnimation();
    virtual void SetStackSize(int size);
    int GetMaxStackSize();
    bool IsStackable();
    int CopyFrom(CCItem* src, int flag);
    static CCItem* CreateFromTemplate(void* resref, void* tag);
    CCItem(const CCItem& other);
    static bool __cdecl CreateItemsFromTemplate(void* resref, void* tag, int stackSize, std::vector<CCItem*>* outItems);
    char pad4A8[0x700 - sizeof(CCObject) - sizeof(CItem)];
};

typedef char CCItemSizeCheck[(sizeof(CCItem) == 0x700) ? 1 : -1];

// FUNCTION: 0x007595A0
bool __cdecl CCItem::CreateItemsFromTemplate(void* resref, void* tag, int stackSize, std::vector<CCItem*>* outItems)
{
    CCItem* item = CreateFromTemplate(resref, tag);
    {
        CCItem* local = item;
        if (item == 0) return false;
        outItems->push_back(local);
    }
    if (stackSize > 1) {
        if (item->IsStackable()) {
            CCItem* cur = item;
            while (0 < stackSize) {
                if (stackSize <= item->GetMaxStackSize()) {
                    cur->SetStackSize(stackSize);
                    break;
                }
                cur->SetStackSize(item->GetMaxStackSize());
                stackSize -= item->GetMaxStackSize();
                cur = new CCItem(*item);
                cur->CopyFrom(item, 0);
                outItems->push_back(cur);
            }
        } else {
            for (int i = 1; i < stackSize; ++i) {
                CCItem* const& copy = new CCItem(*item);
                copy->CopyFrom(item, 0);
                outItems->push_back(copy);
            }
        }
    }
    return true;
}
