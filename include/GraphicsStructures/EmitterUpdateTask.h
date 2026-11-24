#pragma once
#include "Multithreading/Task.h"

namespace GraphicsStructures {
class EmitterUpdateTask : public Multithreading::Task {
public:
    // Inline: built at 0x005420B4 by Task(1), then the vftable and the emitter at +0x18.
    EmitterUpdateTask(void* e) : Task(1), emitter(e) {}
    virtual int Execute(float dt);
    void* emitter;
};
}
