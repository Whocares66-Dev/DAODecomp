#pragma once
#include "Multithreading/Task.h"

namespace Eclipse
{
class UpdateTask : public Multithreading::Task
{
  public:
    // inline: EclipseGame::Run 0x00410C81 calls Task::Task(1), stores the vftable
    // 0x00ADE240, clears +0x18
    UpdateTask() : Multithreading::Task(1)
    {
        finished = 0;
    }
    virtual int Execute(float step);  // override slot 2, matched, 0x00413310
    virtual const wchar_t *GetName(); // new slot 5, matched, 0x00402790
    unsigned char finished;           // +0x18
};
} // namespace Eclipse
