// The original translation unit of the object 0x00401C70..0x00401CA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define LOCSTRING_COPY_CTOR
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "Multithreading/Task.h"
#include "Multithreading/TaskQueue.h"
#include "ECMemory/Pools.h"
#include "Stub.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CTlkTable.h"

extern CTlkTable *g_tlkTable;

extern CClientOptions *g_ClientOptions;

static __forceinline bool LookupText(CTlkTable *table, unsigned id, unsigned char flag, ECBase::ECString *text)
{
    table->unk1C = flag;
    return table->GetString(id, text, 0);
}

// From src/Core/0x00401C70_Multithreading_Task_RunInline.cpp
// FUNCTION: 0x00401C70
int Multithreading::Task::RunInline()
{
    return Execute(1000.0f);
}

// FUNCTION: 0x00401C90
LocString::~LocString()
{
}
