#pragma once

namespace ECResMan
{
class ReadRequest;
}
namespace Multithreading
{
class TaskQueue;

class Task
{
  public:
    Task(int kind);
    // Inline: TaskGroup::~TaskGroup (0x004D7DC0) inlines it (only the vptr
    // store); out-of-line copy 0x00572A50.
    virtual ~Task()
    {
    }
    // 0x00401C70: inline; the first object using a task class (EclipseGame_Main) emits it.
    virtual void RunInline()
    {
        Execute(1000.0f);
    }
    virtual int Execute(float dt) = 0;
    virtual Task *RemoveFromQueue(TaskQueue *queue); // slot 3, 0x004C4E20
    virtual int GetStageCount()
    {
        return 1;
    }

    int queuePriority;
    ECResMan::ReadRequest *statusTask;
    union {
        unsigned int index;
        int priority;
    };
    int unk10[2];
};

// 0x004C4E10: the queue-key extractor (reads its argument's queuePriority, ignores its this).
struct TaskKeyOf
{
    unsigned int operator()(const Task *task) const;
};
} // namespace Multithreading
