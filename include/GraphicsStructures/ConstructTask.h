#pragma once
#include <stddef.h>
#include "Multithreading/Task.h"

namespace GraphicsStructures {
// Base of the Construct*ObjectTask classes: a Multithreading::Task of kind 5 (0x18 bytes) plus the inner task slot.
// sizeof 0x1C; the subclasses add their own members from +0x1C.
class ConstructTask : public Multithreading::Task {
public:
    ConstructTask() : Multithreading::Task(5) { unk18 = 0; }
    union { Multithreading::Task* inner; int unk18; };  // +0x18
};
typedef char chk_ConstructTask_size[sizeof(ConstructTask) == 0x1C ? 1 : -1];
}
