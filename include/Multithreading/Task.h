#pragma once

namespace Multithreading
{
class Task
{
  public:
    Task(int kind);
    // Inline: TaskGroup::~TaskGroup (0x004D7DC0) inlines it (only the vptr
    // store); out-of-line copy 0x00572A50.
    virtual ~Task()
    {
    }
    virtual int RunInline();
    virtual int Execute(float dt) = 0;
    virtual Task *RemoveFromQueue(void *owner);
    virtual int GetStageCount()
    {
        return 1;
    }

    int unk4;
    Task *unk8;
    union {
        unsigned int index;
        int priority;
    };
    int unk10[2];
};
} // namespace Multithreading
