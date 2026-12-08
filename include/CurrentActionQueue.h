#pragma once
// CurrentActionQueue: promoted from the generated draft; offsets and size
// asserted below. sizeof 0x1C (structs.csv / matched files), 0 virtual slots
// own, 0 overrides.
#include <stddef.h>
#include "Core/ListQueue.h"
namespace Gff4 { class RootedFile; }
namespace Gff4 { class BlockRef; }
class Command;
class SubAction;

class CurrentActionQueue
{
  public:
    static int __cdecl BuildSaveTemplate(Gff4::RootedFile *builder); // 0x00746770
    CurrentActionQueue();                                // 0x00745AE0
    void RemoveSubAction(SubAction *command);               // 0x00745240
    void Write(Gff4::BlockRef *gffStruct);                         // 0x00745110
    static void WriteBlank(Gff4::BlockRef *structRef);             // 0x00743D80
    ~CurrentActionQueue();                               // 0x00745C50
    void ReleaseSubActions();                            // 0x00745B10
    int Read(Gff4::BlockRef *structRef);                           // 0x00747100

    Command *command;                        // +0x0 structs.csv
    unsigned char clearedWhileRunning;       // +0x4 structs.csv
    char pad_0005[0x3];                      // +0x5 nothing proves a field here
    SubAction *running;                      // +0x8
    Core::ListQueue<SubAction *> subActions; // +0xC: the constructor 0x00745AE5 builds it with
                                             // ListQueue(0) 0x004C5C60; the sub-actions AddSubAction
                                             // 0x0073D4D0 links in (ClearCurrentCommand 0x0073C77C reads
                                             // SubAction::uninterruptible of the front one)
};
typedef char CurrentActionQueue_off_command[offsetof(CurrentActionQueue, command) == 0x0 ? 1 : -1];
typedef char
    CurrentActionQueue_off_clearedWhileRunning[offsetof(CurrentActionQueue, clearedWhileRunning) == 0x4 ? 1 : -1];
typedef char CurrentActionQueue_off_running[offsetof(CurrentActionQueue, running) == 0x8 ? 1 : -1];
typedef char CurrentActionQueue_off_subActions[offsetof(CurrentActionQueue, subActions) == 0xC ? 1 : -1];
typedef char CurrentActionQueue_size[sizeof(CurrentActionQueue) == 0x1C ? 1 : -1];
