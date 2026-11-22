#include "../../include/CSCommandHandler.h"
// CRules.h embeds an older table interface; keep the complete interface above.
#define C2DASource CRulesTableSource
#include "CRules.h"
#undef C2DASource

class CCCreature {
public:
    bool IsInCombat();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class Commands {
public:
int AttackStart(void* command, void* object);
int AttackEnd(void* command, void* object);
int UseAbilityStart(void* command, void* object);
int UseAbilityEnd(void* command, void* object);
int EndShared(void* command, void* object);
int StartConversationStart(void* command, void* object);
int ExamineStart(void* command, void* object);
int MoveToLocationStart(void* command, void* object);
int MoveToLocationEnd(void* command, void* object);
int MoveToPointsStart(void* command, void* object);
int MoveToPointsEnd(void* command, void* object);
int MoveToObjectStart(void* command, void* object);
int MoveToObjectEnd(void* command, void* object);
int MoveToObjectEnd(int* command, void* object);
int DriveStart(void* command, void* object);
int TurnStart(void* command, void* object);
int TurnEnd(void* command, void* object);
int DropItemStart(void* command, void* object);
int PickupItemStart(void* command, void* object);
int EquipItemEnd(void* command, void* object);
int UseObjectStart(void* command, void* object);
int LockStart(void* command, void* object);
int UnlockStart(void* command, void* object);
int RandomWalkStart(void* command, void* object);
int UnequipItemEnd(void* command, void* object);
int AppearStart(void* command, void* object);
int DisappearStart(void* command, void* object);
int DefaultStart(void* command, void* object);
int ExecuteEffectStart(void* command, void* object);
int ExecuteEffectEnd(void* command, void* object);
int ForceFollowObjectStart(void* command, void* object);
int DoFunctionStart(void* command, void* object);
int GiveItemStart(void* command, void* object);
int TakeItemStart(void* command, void* object);
int JumpToObjectStart(void* command, void* object);
int JumpToLocationStart(void* command, void* object);
int SpeakStringStart(void* command, void* object);
int SpeakStrrefStart(void* command, void* object);
int WaitStart(void* command, void* object);
int PlayAnimationStart(void* command, void* object);
int PlayAnimationEnd(void* command, void* object);
int PlaySoundStart(void* command, void* object);
int DoEventStart(void* command, void* object);
int DeathblowStart(void* command, void* object);
int DeathblowEnd(void* command, void* object);
int SheathingStart(void* command, void* object);
int SwitchWeaponSetsStart(void* command, void* object);
int InteractStart(void* command, void* object);
int InteractEnd(void* command, void* object);
int FlyStart(void* command, void* object);
int FlyEnd(void* command, void* object);
    int FUN_007421D0(void* command, void* object);
    int EquipItemStart(void* command, void* object);
    int UnequipItemStart(void* command, void* object);
    int FUN_00A21F90(void* command, void* object);
};



void* __cdecl operator_new(unsigned int size);

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

extern CRules* g_rules;

__forceinline void AppendColumn(std::vector<unsigned long>& v, const unsigned int& value)
{
    if (v.size() < v.capacity()) {
        v.last = v.fill_one(v.last, value);
    } else {
        v.insert(v.finish(), value);
    }
}

#include <stddef.h>
namespace {
typedef CSCommandHandler StdLayoutClass0;
typedef char StdOffset0_pool[offsetof(StdLayoutClass0, pool) == 0x4 ? 1 : -1];
typedef char StdOffset0_nextSequence[offsetof(StdLayoutClass0, nextSequence) == 0x48 ? 1 : -1];
typedef char StdOffset0_pad_004A[offsetof(StdLayoutClass0, pad_004A) == 0x4A ? 1 : -1];
typedef char StdOffset0_endImmediate[offsetof(StdLayoutClass0, endImmediate) == 0x4C ? 1 : -1];
typedef char StdOffset0_endResult[offsetof(StdLayoutClass0, endResult) == 0x50 ? 1 : -1];
typedef char StdOffset0_startHandlers[offsetof(StdLayoutClass0, startHandlers) == 0x54 ? 1 : -1];
typedef char StdOffset0_endHandlers[offsetof(StdLayoutClass0, endHandlers) == 0x58 ? 1 : -1];
typedef char StdOffset0_movingCommandTypes[offsetof(StdLayoutClass0, movingCommandTypes) == 0x5C ? 1 : -1];
typedef char StdOffset0_combatAnimTable[offsetof(StdLayoutClass0, combatAnimTable) == 0x6C ? 1 : -1];
}

// From src/Game/0x00742190_CSCommandHandler_End.cpp
// FUNCTION: 0x00742190
int CSCommandHandler::End(void* object, void* command, int result, int extra)
{
    unsigned int idx = 0;
    if (command != 0) {
        idx = ((unsigned char*)command)[2];
    }
    endImmediate = extra;
    endResult = result;
    if (endHandlers[idx] != 0) {
        return (((Commands*)this)->*endHandlers[idx])(command, object);
    }
    return 0;
}

// From src/Game/0x00742DA0_CSCommandHandler_Start.cpp
// FUNCTION: 0x00742DA0
int CSCommandHandler::Start(void* object, void* command)
{
    if (command != 0 && object != 0) {
        unsigned int idx = ((unsigned char*)command)[2];
        if (startHandlers[idx] != 0) {
            void** slot = *(void***)((char*)object + 0x2dc);
            if (slot != 0) {
                *slot = command;
            }
            typedef void (__thiscall *VFn)(void* self, unsigned char b);
            VFn f = (VFn)((*(void***)object)[0x3b]);
            f(object, ((unsigned char*)command)[2]);
            return (((Commands*)this)->*startHandlers[idx])(command, object);
        }
    }
    return 0;
}

// From src/Game/0x00745250_CSCommandHandler_GetMovementMode.cpp
// FUNCTION: 0x00745250
int CSCommandHandler::GetMovementMode(void* creature, unsigned int commandType)
{
    int mode = 0;
    if (movingCommandTypes.VectorContains(&commandType)) {
        CCCreature* c = (CCCreature*)creature;
        if (c->IsInCombat()) {
            mode = 1;
        } else {
            char flag = *(char*)(*(int*)((char*)c + 0xc60) + 10);
            mode = flag ? 1 : 2;
        }
    }
    return mode;
}

// From src/Game/0x00745CC0_CSCommandHandler_CSCommandHandler.cpp
// FUNCTION: 0x00745CC0
CSCommandHandler::~CSCommandHandler()
{
    if (startHandlers != 0) {
        operator delete(startHandlers);
        startHandlers = 0;
    }
    if (endHandlers != 0) {
        operator delete(endHandlers);
        endHandlers = 0;
    }
    pool.ReleaseAll();
}

// From src/Game/0x00746840_CSCommandHandler_CSCommandHandler.cpp
// FUNCTION: 0x00746840
CSCommandHandler::CSCommandHandler() : pool(0x20), movingCommandTypes(0), combatAnimTable()
{
    nextSequence = 1;
    endImmediate = 0;
}

// From src/Game/0x00747480_CSCommandHandler_Initialize.cpp
// FUNCTION: 0x00747480
void CSCommandHandler::Initialize()
{
    startHandlers = (CSEndHandler*)operator_new(0xac);
    endHandlers = (CSEndHandler*)operator_new(0xac);
    int i = 0;
    do {
        *(int*)((char*)startHandlers + i) = 0;
        *(int*)((char*)endHandlers + i) = 0;
        i = i + 4;
    } while (i < 0xac);
    startHandlers[1] = (CSEndHandler)&Commands::AttackStart;
    endHandlers[1] = (CSEndHandler)&Commands::AttackEnd;
    startHandlers[0x19] = (CSEndHandler)&Commands::UseAbilityStart;
    endHandlers[0x19] = (CSEndHandler)&Commands::UseAbilityEnd;
    startHandlers[0x1a] = &Commands::FUN_007421D0;
    endHandlers[0x1a] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x12] = (CSEndHandler)&Commands::StartConversationStart;
    endHandlers[0x12] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x13] = (CSEndHandler)&Commands::ExamineStart;
    endHandlers[0x13] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x14] = (CSEndHandler)&Commands::MoveToLocationStart;
    endHandlers[0x14] = (CSEndHandler)&Commands::MoveToLocationEnd;
    startHandlers[0x16] = (CSEndHandler)&Commands::MoveToPointsStart;
    endHandlers[0x16] = (CSEndHandler)&Commands::MoveToPointsEnd;
    startHandlers[0x15] = (CSEndHandler)&Commands::MoveToObjectStart;
    endHandlers[0x15] = (CSEndHandler)(int (Commands::*)(void*, void*))&Commands::MoveToObjectEnd;
    startHandlers[0x21] = (CSEndHandler)&Commands::DriveStart;
    endHandlers[0x21] = (CSEndHandler)(int (Commands::*)(int*, void*))&Commands::MoveToObjectEnd;
    startHandlers[0x29] = (CSEndHandler)&Commands::TurnStart;
    endHandlers[0x29] = (CSEndHandler)&Commands::TurnEnd;
    startHandlers[0x1b] = (CSEndHandler)&Commands::DropItemStart;
    endHandlers[0x1b] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x1c] = (CSEndHandler)&Commands::PickupItemStart;
    endHandlers[0x1c] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x1d] = &Commands::EquipItemStart;
    endHandlers[0x1d] = (CSEndHandler)&Commands::EquipItemEnd;
    startHandlers[0x1e] = &Commands::UnequipItemStart;
    endHandlers[0x1e] = (CSEndHandler)&Commands::UnequipItemEnd;
    startHandlers[0x1f] = (CSEndHandler)&Commands::UseObjectStart;
    endHandlers[0x1f] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x17] = (CSEndHandler)&Commands::LockStart;
    endHandlers[0x17] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x18] = (CSEndHandler)&Commands::UnlockStart;
    endHandlers[0x18] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x20] = (CSEndHandler)&Commands::ExecuteEffectStart;
    endHandlers[0x20] = (CSEndHandler)&Commands::ExecuteEffectEnd;
    startHandlers[2] = &Commands::AppearStart;
    endHandlers[2] = (CSEndHandler)&Commands::EndShared;
    startHandlers[3] = &Commands::DisappearStart;
    endHandlers[3] = (CSEndHandler)&Commands::EndShared;
    startHandlers[4] = (CSEndHandler)&Commands::ForceFollowObjectStart;
    endHandlers[4] = (CSEndHandler)&Commands::EndShared;
    startHandlers[5] = (CSEndHandler)&Commands::RandomWalkStart;
    endHandlers[5] = (CSEndHandler)&Commands::EndShared;
    startHandlers[6] = (CSEndHandler)&Commands::DoFunctionStart;
    endHandlers[6] = (CSEndHandler)&Commands::EndShared;
    startHandlers[7] = (CSEndHandler)&Commands::GiveItemStart;
    endHandlers[7] = (CSEndHandler)&Commands::EndShared;
    startHandlers[8] = (CSEndHandler)&Commands::TakeItemStart;
    endHandlers[8] = (CSEndHandler)&Commands::EndShared;
    startHandlers[9] = (CSEndHandler)&Commands::JumpToObjectStart;
    endHandlers[9] = (CSEndHandler)&Commands::EndShared;
    startHandlers[10] = (CSEndHandler)&Commands::JumpToLocationStart;
    endHandlers[10] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0xb] = (CSEndHandler)&Commands::SpeakStringStart;
    endHandlers[0xb] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0xc] = (CSEndHandler)&Commands::SpeakStrrefStart;
    endHandlers[0xc] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0xd] = (CSEndHandler)&Commands::WaitStart;
    endHandlers[0xd] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0xe] = (CSEndHandler)&Commands::PlayAnimationStart;
    endHandlers[0xe] = (CSEndHandler)&Commands::PlayAnimationEnd;
    startHandlers[0xf] = (CSEndHandler)&Commands::PlaySoundStart;
    endHandlers[0xf] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x10] = (CSEndHandler)&Commands::DefaultStart;
    endHandlers[0x10] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x11] = (CSEndHandler)&Commands::DefaultStart;
    endHandlers[0x11] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x24] = (CSEndHandler)&Commands::DoEventStart;
    endHandlers[0x24] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x26] = (CSEndHandler)&Commands::DeathblowStart;
    endHandlers[0x26] = (CSEndHandler)&Commands::DeathblowEnd;
    startHandlers[0x27] = (CSEndHandler)&Commands::SheathingStart;
    endHandlers[0x27] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x28] = (CSEndHandler)&Commands::SwitchWeaponSetsStart;
    endHandlers[0x28] = (CSEndHandler)&Commands::EndShared;
    startHandlers[0x25] = (CSEndHandler)&Commands::InteractStart;
    endHandlers[0x25] = (CSEndHandler)&Commands::InteractEnd;
    startHandlers[0x2a] = (CSEndHandler)&Commands::FlyStart;
    endHandlers[0x2a] = (CSEndHandler)&Commands::FlyEnd;

    unsigned int type;
    type = 0x12;
    if (((Core*)&movingCommandTypes)->VectorIndexOf<unsigned int>(&type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x14;
    if (((Core*)&movingCommandTypes)->VectorIndexOf<unsigned int>(&type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x16;
    if (((Core*)&movingCommandTypes)->VectorIndexOf<unsigned int>(&type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x15;
    if (((Core*)&movingCommandTypes)->VectorIndexOf<unsigned int>(&type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x1f;
    if (((Core*)&movingCommandTypes)->VectorIndexOf<unsigned int>(&type) == -1)
        movingCommandTypes.push_back(type);
    type = 0x21;
    if (((Core*)&movingCommandTypes)->VectorIndexOf<unsigned int>(&type) == -1)
        movingCommandTypes.push_back(type);

    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0x5e));
    int column = table->FindColumn(0x2e34881);
    unsigned char flag;
    for (int row = 0; row < 0x2b; ++row)
        table->GetBoolByIndices(row, column, &flag);
    std::vector<unsigned long> third(0);
    std::vector<unsigned long> first(0);
    std::vector<unsigned long> second(0);
    type = 0x79d3e5b1;
    AppendColumn(third, type);
    type = 0x0868dfa9;
    AppendColumn(second, type);
    type = 0x052bea01;
    AppendColumn(second, type);
    type = 0x1de44006;
    AppendColumn(second, type);
    type = 0x97f088c1;
    AppendColumn(first, type);
    combatAnimTable.Load(0x66, &first, &second, &third);
}
