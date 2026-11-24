#include <xutility>
#include "CSubActionController.h"  // verified class header (tools/adopt.py)
#include "CombatAnimPicker.h"
#include "SubActionPool.h"  // verified class header (tools/adopt.py)

// The progress types and the table's key columns are ECDynArray<unsigned int>s (count constructor 0x0040D610).
typedef unsigned int ColumnId;
typedef ECBase::ECDynArray<ColumnId> CombatColumns;
// out of line in the exe: push_back 0x007A8330 and insert(where, value) 0x004AC010
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
template<> std::vector<unsigned int>::iterator std::vector<unsigned int>::insert(iterator where, const unsigned int& value);
// The arrays' destructors are inline: the exe tears them down with the out-of-line _Tidy (0x0046C760).
template<> void std::vector<unsigned int>::_Tidy() throw();
template<> inline ECBase::ECDynArray<unsigned int>::~ECDynArray() {}

// The key columns are appended with push_back's body written out (the exe inlines it here, while the progress
// types' push_back is the out-of-line call).
class ColumnInsertion : public CombatColumns {
public:
    static __forceinline void Append(CombatColumns& columns, const ColumnId& value) {
        ColumnInsertion& c = static_cast<ColumnInsertion&>(columns);
        unsigned int size = c._Myfirst ? (unsigned int)(c._Mylast - c._Myfirst) : 0u;
        unsigned int capacity = c._Myfirst ? (unsigned int)(c._Myend - c._Myfirst) : 0u;
        if (size < capacity) {
            ColumnId* next = c._Mylast;
            *next++ = value;
            c._Mylast = next;
        } else {
            c.insert(c.end(), value);
        }
    }
};

class Core {
public:
    template<class T> int VectorIndexOf(const T& value);
};

// Loading is not yet declared by the shared table header.
class CombatAnimTableLoader : public CombatAnimTable {
public:
    void FUN_00A3B240(unsigned int tableId, const CombatColumns& firstColumns,
              const CombatColumns& secondColumns, const CombatColumns& thirdColumns);
};

struct SubAction;
class CCObject;
class CSSubActionHandler;
typedef int (CSSubActionHandler::*ActionHandler)(SubAction*, CCObject*);


class CSSubActionHandler : public CSubActionController {
public:
    virtual ~CSSubActionHandler();
    virtual void Initialize();
    virtual void Execute();
    SubActionPool pool;
    ActionHandler* handlers;
    ActionHandler* commandSteps;
    CombatColumns progressTypes;
    CombatAnimPicker combatAnimPicker;

    // The three no-op handlers were folded to Stub::ReturnTrue_8 by the linker.
    int HandleAction1D(SubAction* action, CCObject* owner);
    int HandleAction29(SubAction* action, CCObject* owner);
    int HandleAction31(SubAction* action, CCObject* owner);
    __forceinline void InitializeCombatProgress(ColumnId value);
    int Swing(SubAction* action, CCObject* owner);
    int AttackPendingTurn(SubAction* action, CCObject* owner);
    int ShotPending(SubAction* action, CCObject* owner);
    int WaitForAnimationLength(SubAction* action, CCObject* owner);
    int AimWait(SubAction* action, CCObject* owner);
    int Conjure(SubAction* action, CCObject* owner);
    int UseAbility(SubAction* action, CCObject* owner);
    int Talk(SubAction* action, CCObject* owner);
    int ApproachMelee(SubAction* action, CCObject* owner);
    int MoveToLocation(SubAction* action, CCObject* owner);
    int MoveToMultiLocations(SubAction* action, CCObject* owner);
    int ApproachRanged(SubAction* action, CCObject* owner);
    int Fly(SubAction* action, CCObject* owner);
    int TurnToObject(SubAction* action, CCObject* owner);
    int TurnToPoint(SubAction* action, CCObject* owner);
    int Turn(SubAction* action, CCObject* owner);
    int Drive(SubAction* action, CCObject* owner);
    int ForceFollowObject(SubAction* action, CCObject* owner);
    int DropItem(SubAction* action, CCObject* owner);
    int PickUpItem(SubAction* action, CCObject* owner);
    int Equip(SubAction* action, CCObject* owner);
    int Unequip(SubAction* action, CCObject* owner);
    int UseObject(SubAction* action, CCObject* owner);
    int SwitchWeaponSet(SubAction* action, CCObject* owner);
    int DrawOrSheathe(SubAction* action, CCObject* owner);
    int GiveItem(SubAction* action, CCObject* owner);
    int TakeItem(SubAction* action, CCObject* owner);
    int JumpToObject(SubAction* action, CCObject* owner);
    int JumpToLocation(SubAction* action, CCObject* owner);
    int SpeakString(SubAction* action, CCObject* owner);
    int SpeakStrref(SubAction* action, CCObject* owner);
    int Wait(SubAction* action, CCObject* owner);
    int PlayAnimation(SubAction* action, CCObject* owner);
    int ApplyOrRemoveAnimationTree(SubAction* action, CCObject* owner);
    int StayNearObject(SubAction* action, CCObject* owner);
    int StayNearObjectBand(SubAction* action, CCObject* owner);
    int StayNearLocation(SubAction* action, CCObject* owner);
    int CommandStep(SubAction* action, CCObject* owner);
    int ExecuteEffect(SubAction* action, CCObject* owner);
    int InteractWithObject(SubAction* action, CCObject* owner);
    int AttackPrepare(SubAction* action, CCObject* owner);
    int UseAbilityPending(SubAction* action, CCObject* owner);
};

__forceinline void CSSubActionHandler::InitializeCombatProgress(ColumnId value)
{
    int idx = ((Core*)&progressTypes)->VectorIndexOf(value);
    if (idx == -1) {
        progressTypes.push_back(value);
    }

    CombatColumns thirdColumns(0);
    CombatColumns firstColumns(0);
    CombatColumns secondColumns(0);
    value = 0xe4d64bce;
    ColumnInsertion::Append(secondColumns, value);
    value = 0x1de44006;
    ColumnInsertion::Append(firstColumns, value);
    ((CombatAnimTableLoader*)&combatAnimPicker)->FUN_00A3B240(0x68, firstColumns, secondColumns, thirdColumns);
}

// FUNCTION: 0x007AB8D0
void CSSubActionHandler::Initialize()
{
    handlers = static_cast<ActionHandler*>(::operator new(54 * sizeof(ActionHandler)));
    for (int i = 0; i < 54; ++i)
        handlers[i] = 0;
    commandSteps = static_cast<ActionHandler*>(::operator new(43 * sizeof(ActionHandler)));
    for (int i = 0; i < 43; ++i)
        commandSteps[i] = 0;

    handlers[1] = &CSSubActionHandler::Swing;
    handlers[0xd] = &CSSubActionHandler::AttackPendingTurn;
    handlers[2] = &CSSubActionHandler::ShotPending;
    handlers[3] = &CSSubActionHandler::WaitForAnimationLength;
    handlers[6] = &CSSubActionHandler::AimWait;
    handlers[7] = &CSSubActionHandler::Conjure;
    handlers[8] = &CSSubActionHandler::UseAbility;
    handlers[0xc] = &CSSubActionHandler::Talk;
    handlers[4] = &CSSubActionHandler::ApproachMelee;
    handlers[0xe] = &CSSubActionHandler::MoveToLocation;
    handlers[0x34] = &CSSubActionHandler::MoveToMultiLocations;
    handlers[0xf] = &CSSubActionHandler::ApproachRanged;
    handlers[0x2f] = &CSSubActionHandler::Fly;
    handlers[0x27] = &CSSubActionHandler::TurnToObject;
    handlers[0x28] = &CSSubActionHandler::TurnToPoint;
    handlers[0x2a] = &CSSubActionHandler::Turn;
    handlers[0x10] = &CSSubActionHandler::Drive;
    handlers[0x1b] = &CSSubActionHandler::ForceFollowObject;
    handlers[0x11] = &CSSubActionHandler::DropItem;
    handlers[0x12] = &CSSubActionHandler::PickUpItem;
    handlers[0x13] = &CSSubActionHandler::Equip;
    handlers[0x14] = &CSSubActionHandler::Unequip;
    handlers[0x15] = &CSSubActionHandler::UseObject;
    handlers[0x16] = &CSSubActionHandler::SwitchWeaponSet;
    handlers[0x30] = &CSSubActionHandler::DrawOrSheathe;
    handlers[0x1d] = &CSSubActionHandler::HandleAction1D;
    handlers[0x1e] = &CSSubActionHandler::GiveItem;
    handlers[0x1f] = &CSSubActionHandler::TakeItem;
    handlers[0x20] = &CSSubActionHandler::JumpToObject;
    handlers[0x21] = &CSSubActionHandler::JumpToLocation;
    handlers[0x22] = &CSSubActionHandler::SpeakString;
    handlers[0x23] = &CSSubActionHandler::SpeakStrref;
    handlers[0x24] = &CSSubActionHandler::Wait;
    handlers[0x25] = &CSSubActionHandler::PlayAnimation;
    handlers[5] = &CSSubActionHandler::ApplyOrRemoveAnimationTree;
    handlers[0x29] = &CSSubActionHandler::HandleAction29;
    handlers[0x2c] = &CSSubActionHandler::StayNearObject;
    handlers[0x2d] = &CSSubActionHandler::StayNearObjectBand;
    handlers[0x2e] = &CSSubActionHandler::StayNearLocation;
    handlers[0x31] = &CSSubActionHandler::HandleAction31;
    handlers[0x32] = &CSSubActionHandler::CommandStep;
    handlers[0x33] = &CSSubActionHandler::ExecuteEffect;
    handlers[0x35] = &CSSubActionHandler::InteractWithObject;
    commandSteps[1] = &CSSubActionHandler::AttackPrepare;
    commandSteps[0x19] = &CSSubActionHandler::UseAbilityPending;

    InitializeCombatProgress(7u);
}
