#pragma once
// GraphicsStructures::ConstructTask: the base of the Construct*ObjectTask
// classes (Object, Merge, MorphMerge, Crust and LightmapForExistingModel): a
// Multithreading::Task (0x18 bytes) of kind 5 plus one word, the constructed
// object. RTTI: the exe has the type descriptor (0x00BF8974) but no vftable of
// its own (an abstract base: Execute stays pure).
//
// Size 0x1C: every derived class starts its own members at +0x1C
// (ConstructObjectTask::unk1C, ConstructMergeObjectTask +0x1C,
// ConstructMorphMergeObjectTask +0x1C: structs.csv
// ConstructMorphMergeObjectTask.field1C, the event stored by its constructor
// 0x005794F0). Constructor: inline in every derived constructor, `push 5; call
// 0x004C4DA0` (Task::Task) and then `mov dword ptr [esi+0x18], 0`:
// 0x00572A88/0x00572A8F (ConstructMergeObjectTask), 0x00572AF8/0x00572B01
// (Crust), 0x00576FC8/0x00576FCF, 0x005774C8/0x005774D1 (ConstructObjectTask),
// 0x00578228, 0x00578289, 0x00579518/0x00579527 (MorphMerge).
#include "Multithreading/Task.h"
#include <stddef.h>
namespace Graphics { class IBaseObject; }

namespace GraphicsStructures
{
class ConstructTask : public Multithreading::Task
{
  public:
    ConstructTask() : Multithreading::Task(5)
    {
        constructedObject = 0;
    }
    // +0x18: the object the subclass's Execute builds
    // (ConstructObjectTask::Execute 0x00572C40 stores the manager's result here,
    // MorphMerge's 0x00572E3B `mov [esi+0x18],eax`); its class differs per
    // subclass and the exe does not show a common one.
    Graphics::IBaseObject *constructedObject;
};
typedef char ConstructTask_size[sizeof(ConstructTask) == 0x1C ? 1 : -1];
typedef char ConstructTask_off_constructedObject[offsetof(ConstructTask, constructedObject) == 0x18 ? 1 : -1];
} // namespace GraphicsStructures
