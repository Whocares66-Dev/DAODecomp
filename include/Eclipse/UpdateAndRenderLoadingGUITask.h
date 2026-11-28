#pragma once
#include "Multithreading/Task.h"

namespace Eclipse
{
// vftable 0x00AF6C80: slot 0 Task's scalar deleting destructor (folded: this
// class adds no destructor of its own), 1 Task::RunInline, 2 Execute, 3
// Task::RemoveFromQueue, 4 GetStageCount (0x0079B310, folded: returns 1).
class UpdateAndRenderLoadingGUITask : public Multithreading::Task
{
  public:
    // inline: IGraphicsInternal::RenderFrame 0x0052A65B calls Task::Task(2),
    // stores the vftable, clears unk18
    UpdateAndRenderLoadingGUITask() : Multithreading::Task(2)
    {
        unk18 = false;
    }
    virtual int Execute(float unused);
    virtual int GetStageCount();
    void WaitUntilFinished();
    static const float kStep;
    bool unk18; // +0x18 own, 1 files; also: bool flag18 (used, 1 files)
};
} // namespace Eclipse
