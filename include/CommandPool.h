#pragma once
#include "ChunkPool.h"
#include "Command.h"
#include <new>

namespace Core
{
template <class T> class ListQueue;
}

class CommandPool : public ChunkPool<Command>
{
  public:
    Command *AllocateCommand();                           // 0x00674A90
    void ReleaseQueue(Core::ListQueue<Command *> *queue); // 0x00698420
};
