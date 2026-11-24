#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
// Candidate for 0x006B6BC0 CCCreature::SetLocation.
#include <xmmintrin.h>
#include <CGameObject.h>
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

class CCArea;
class CCCreature;
class CGameObject;

class CreaturePoolRef {
public:
    ECBase::ECString GetName();
};

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;
    __forceinline unsigned short GetAppearanceType() const { return appearanceType; }
};

class CScriptEvent {
public:
    CScriptEvent();
    char pad0[0x20];
    int field20;
    char pad1[0x50 - 0x24];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, void* a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    unsigned int GetGameObjectById(int id);
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    char pad0[0x62c];
    Graphics::ISceneInstance* sceneInstance;
    void* RoomAt(void* point);
    void SetFocusObject(void* object);
    void AddPooledObject(const ECBase::ECString& templateName, unsigned int id);
};

class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void OnPositionChanged(void* oldPos, bool flag);
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual int GetArea();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void SetLocation(CCArea* area, void* position, int flag);
    char pad18[0x120 - 0x18];
    __m128 position120;                      // 0x120
    char pad130[0x440 - 0x130];
    CCArea* Area();
    int IsEventEnabled(unsigned int key);
};

class CCCreature : public CCObject {
public:
    char pad440[0x7b0 - 0x440];
    CAppearance* appearance;                 // 0x7b0
    char pad7b4[0xa0c - 0x7b4];
    int selectionVfxRow;                     // 0xa0c
    char pada10[0xb60 - 0xa10];
    void* creaturePoolRef;                   // 0xb60
    char padb64[0xb98 - 0xb64];
    ECBase::ECDynArray<unsigned int> ownedAreasOfEffect; // 0xb98 (first at 0xb9c)
    char padba8[0xc54 - 0xba8];
    int spawnEventSent;                      // 0xc54
    char padc58[0xd10 - 0xc58];
    __m128 mapIconPosition;                  // 0xd10

    void CreatePhysicsController(float a, float b);
    void SetSelectionVfx(int row, bool flag);
    void SetEquippedItemsEffectsActive(bool active);
    void SetupMovementPath();
    void ReattachAreasOfEffect(void* pos, int id);
    void SetLocation(CCArea* area, void* position, int flag);
};

// FUNCTION: 0x006B6BC0
void CCCreature::SetLocation(CCArea* area, void* position, int flag)
{
    if (area != 0)
    {
        if (GetArea() != (int)area)
        {
            if (spawnEventSent == 0)
            {
                if (IsEventEnabled(3) == 1)
                {
                    CScriptEvent* ev = new CScriptEvent();
                    ev->field20 = 3;
                    int a = CGameObject_data.Get();
                    int b = CGameObject_data.Get();
                    AIMaster* ai = g_clientExoApp->aiMaster;
                    ai->AddEventDeltaTime(0, 0, b, a, 10, ev);
                }
            }
            spawnEventSent = 1;
        }
    }
    CCObject::SetLocation(area, position, flag);
    for (unsigned int i = 0; i < ownedAreasOfEffect.size(); ++i)
    {
        unsigned int* p = &ownedAreasOfEffect[i];
        CGameObject* o = (CGameObject*)g_clientExoApp->GetGameObjectById(*p);
        if (o != 0)
        {
            if (o->vf0C() != 0)
            {
                CCObject* effect = (CCObject*)o->vf0C();
                effect->SetLocation(area, position, 0);
            }
        }
    }
    SetupMovementPath();
    ReattachAreasOfEffect(position, ((CGameObject*)area)->CGameObject_data.Get());
    int id = CGameObject_data.Get();
    if (id == g_clientExoApp->GetControlledCreatureId())
    {
        CCArea* a = Area();
        if (a != 0)
        {
            void* room = a->RoomAt(&position120);
            a->SetFocusObject(room);
        }
    }
    CCArea* cur = (CCArea*)GetArea();
    if (cur != 0 && cur->sceneInstance != 0)
    {
        if (cur->sceneInstance->GetPhysicsScene(0) != 0 && appearance->GetAppearanceType() != 0)
        {
            float neg1 = -1.0f;
            CreatePhysicsController(neg1, neg1);
            OnPositionChanged(position, true);
        }
    }
    SetSelectionVfx(selectionVfxRow, true);
    SetEquippedItemsEffectsActive(true);
    if (area != 0 && creaturePoolRef != 0)
    {
        area->AddPooledObject(((CreaturePoolRef*)&creaturePoolRef)->GetName(), CGameObject_data.Get());
    }
    mapIconPosition = position120;
}
