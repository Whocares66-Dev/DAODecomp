#include "CGameObject.h"
#include "ItemPossessor.h"

class CCArea;
class PlaceableStateTable;

class PlaceableStateTable {
public:
    char pad0[0x20];
    int stateCount;
    unsigned int GetTransitionAnimation(unsigned short fromState, unsigned short toState);
    unsigned short GetAction(int state, unsigned int index);
};

class CCArea {
public:
    void VisitCreatures_NoOp();
    char pad0[0x608];
    unsigned char unk608;
};

class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();

    CCArea* Area();
    unsigned char IsAnimationLooping(int animId);
    void SetNextAnimation(int animId);
    void SetObjectInteractive(unsigned char value);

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
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void ForScript_DestroyObject(int param_1);
    char pad0[0x440 - 0x18];
};

class CCPlaceable : public CCObject, public ItemPossessor {
public:
    bool IsRemovedWhenDead();
    void ApplyWalkPatch(unsigned short param_1, int param_2);
    void UpdateDoorCollision(bool param_1);
    void RefreshActionLabels(bool enabled);

    char pad0[0x638 - 0x444];
    unsigned char baseType;
    char pad1[0x654 - 0x639];
    PlaceableStateTable* stateTable;
    unsigned short state;
    char pad2[0x66C - 0x65A];
    int health;
    char pad3[0x6A8 - 0x670];
    int roomId1;
    int roomId2;
    int doorMoving;
    char pad4[0x6CC - 0x6B4];
    unsigned char stateAnimationPlaying;

    void ForScript_SetPlaceableState(int param_1, int param_2);
};

// FUNCTION: 0x0074F9D0
void CCPlaceable::ForScript_SetPlaceableState(int param_1, int param_2)
{
    if (stateTable != 0 && (state != (unsigned short)param_1 || param_2 != 0)) {
        if (baseType == 1)
            doorMoving = 1;
        unsigned int animId = stateTable->GetTransitionAnimation(state, param_1);
        unsigned int animId_00 = stateTable->GetTransitionAnimation(param_1, 0xffff);
        if (param_2 == 0) {
            if (animId != 0) {
                Play(animId, 1.0f, -1.0f, 1);
                if (IsAnimationLooping(animId) == 0)
                    stateAnimationPlaying = 1;
                else if (stateAnimationPlaying != 0)
                    stateAnimationPlaying = 0;
            }
            if (animId_00 != 0)
                SetNextAnimation(animId_00);
        } else {
            if (animId_00 != 0)
                Play(animId_00, 1.0f, -2.0f, 1);
            if (health <= 0 && IsRemovedWhenDead())
                ForScript_DestroyObject(0);
        }
        if (roomId1 != -1 || roomId2 != -1) {
            CCArea* area = GetArea();
            if (area != 0)
                area->unk608 = 1;
        }
        unsigned short oldState = state;
        state = (unsigned short)((int)(unsigned short)param_1 < stateTable->stateCount ? param_1 : 0);
        ApplyWalkPatch(oldState, 1);
        CCArea* a2 = Area();
        if (a2 != 0) {
            UpdateDoorCollision(false);
            ApplyWalkPatch(state, 0);
            if (param_2 == 0)
                a2->VisitCreatures_NoOp();
        }
        unsigned short act0 = stateTable->GetAction(state, 0);
        unsigned short act1 = stateTable->GetAction(state, 1);
        if (act0 == 0 && act1 == 0)
            SetObjectInteractive(0);
        RefreshActionLabels(true);
    }
}
