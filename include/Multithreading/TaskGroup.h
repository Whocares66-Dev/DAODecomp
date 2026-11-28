#pragma once
#include "Multithreading/Task.h"
#include "Multithreading/AtomicInt.h"
#include "ECBase/ECDynArray.h"

namespace Multithreading
{
// A task that runs a list of tasks. RTTI base Task; vftable 0x00AF0F70. Size
// 0x34 (members up to +0x24 + 0x10). Constructor 0x004D7EA0, destructor
// 0x004D7DC0.
class TaskGroup : public Task
{
  public:
    TaskGroup();
    virtual ~TaskGroup();                       // slot 0, 0x004D7E40 (scalar deleting)
    virtual int RunInline();                    // slot 1, 0x004D7CA0
    virtual int Execute(float dt);              // slot 2, 0x004D7D40
    virtual Task *RemoveFromQueue(void *owner); // slot 3, 0x004D7E60
    virtual int GetStageCount();                // slot 4, 0x0045F4E0: tasks.size() (folded)
    virtual const wchar_t *GetName();           // slot 5, 0x004D7E30: L"TaskGroup"

    void RunNextTask(); // 0x004D7C40: claims the next task index from unk1C and
                        // runs it
    void Wait();        // 0x004D7CD0: runs tasks until none is left, then waits for
                        // unk18 and the running count unk20
    void Begin();       // 0x004D7D60: unk1C = count - 1, unk20 = count (both
                        // AtomicInt::Exchange)

    bool unk18;                       // +0x18, set by the constructor
    bool unk19;                       // +0x19, set by the constructor
    AtomicInt unk1C;                  // +0x1C, Exchange(-1) in the constructor
    AtomicInt unk20;                  // +0x20, Exchange(count) in Begin; 0 in the constructor
    ECBase::ECDynArray<Task *> tasks; // +0x24
};
} // namespace Multithreading
