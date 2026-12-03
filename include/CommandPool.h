#pragma once
#include "ChunkPool.h"
#include "Command.h"
#include <new>

class CommandPool : public ChunkPool<Command>
{
  public:
    __declspec(noalias) void ReleaseCommand(void *command); // 0x0066E3A0: __thiscall, ecx unused (callers
                                                            // pass an unrelated receiver), ret 4
    Command *AllocateCommand();                             // 0x00674A90
    void ReleaseQueue(void *listQueue);                     // 0x00698420
};
