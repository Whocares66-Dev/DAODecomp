#pragma once

#include "CCommandController.h"
inline CCommandController::~CCommandController() {}

#include "CommandPool.h"
#include "ECBase/ECDynArray.h"
#include <windows.h>
#undef GetObject  // CDataArrays::GetObject, not wingdi.h's GetObjectA
#include <C2DASource.h>




class CombatAnimTable {
public:
    CombatAnimTable();
    ~CombatAnimTable();
    int pad[0x14];
void Load(unsigned int tableId, void* firstColumns, void* secondColumns, void* thirdColumns);
};

class Commands;
typedef int (Commands::*CSEndHandler)(void*, void*);
class CSCommandHandler;

class CSCommandHandler : public CCommandController {
public:
    virtual ~CSCommandHandler();  // slot 0, 0x00745DD0
    virtual void Initialize();  /* override slot 1, not yet matched */
    virtual int Start(void* object, void* command);  // override slot 2, matched, 0x00742DA0
    virtual int End(void* object, void* command, int result, int extra);  // override slot 3, matched, 0x00742190
    CSCommandHandler();
    CSEndHandler GetEndHandler(unsigned int idx);
    int GetMovementMode(void* creature, unsigned int commandType);
    CommandPool pool;  // +0x4 own, 13 files [width from tsv]
    unsigned short nextSequence;  // +0x48 own, 5 files; also: uint16_t nextSequence (structs.csv, 1 files)
    char pad_004A[0x2];  // +0x4A unproven
    int endImmediate;  // +0x4C own, 5 files
    int endResult;  // +0x50 own, 5 files
    CSEndHandler* startHandlers;  // +0x54 own, 4 files; also: CSStartHandler* startHandlers (own, 1 files)
    CSEndHandler* endHandlers;  // +0x58 own, 2 files; also: void** endHandlers (own, 2 files)
    ECBase::ECDynArray<unsigned int> movingCommandTypes;  // +0x5C own, 4 files
    CombatAnimTable combatAnimTable;  // +0x6C own, 4 files [width from tsv]
};
