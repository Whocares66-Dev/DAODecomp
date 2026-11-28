#pragma once
#include "Multithreading/Task.h"
#include "Quaternion.h"

namespace GraphicsStructures
{
// ObjectNodeEmitter::BuildUpdateContext (0x0053EBC0) writes the four input
// vectors, the inheritance flag, and the current and previous emitter
// transforms.
struct EmitterUpdateContext
{
    Math::Vector4f vectors[4];
    unsigned char inheritsMotion;                // +0x40
    Math::Vector4f inheritPosition;              // +0x50
    Math::Vector4f previousInheritPosition;      // +0x60
    Quaternion inheritRotation;                  // +0x70
    Quaternion previousInheritRotationConjugate; // +0x80
};

class EmitterUpdateTask : public Multithreading::Task
{
  public:
    // Inline: built at 0x005420B4 by Task(1), then the vftable and the emitter at
    // +0x18.
    EmitterUpdateTask(void *e) : Task(1), emitter(e)
    {
    }
    virtual int Execute(float dt);
    void *emitter;
};
} // namespace GraphicsStructures
