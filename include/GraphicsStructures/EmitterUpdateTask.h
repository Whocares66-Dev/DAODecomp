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
    // The emitters' Update builds one per substep (0x00553761): the vectors'
    // x, y, z zeroed and both rotations the identity.
    EmitterUpdateContext()
    {
        vectors[0].x = 0.0f;
        vectors[0].y = 0.0f;
        vectors[0].z = 0.0f;
        vectors[1].x = 0.0f;
        vectors[1].y = 0.0f;
        vectors[1].z = 0.0f;
        vectors[2].x = 0.0f;
        vectors[2].y = 0.0f;
        vectors[2].z = 0.0f;
        vectors[3].x = 0.0f;
        vectors[3].y = 0.0f;
        vectors[3].z = 0.0f;
        inheritPosition.x = 0.0f;
        inheritPosition.y = 0.0f;
        inheritPosition.z = 0.0f;
        previousInheritPosition.x = 0.0f;
        previousInheritPosition.y = 0.0f;
        previousInheritPosition.z = 0.0f;
        inheritRotation = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
        previousInheritRotationConjugate = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
    }
    Math::Vector4f vectors[4];
    unsigned char inheritsMotion;                // +0x40
    Math::Vector4f inheritPosition;              // +0x50
    Math::Vector4f previousInheritPosition;      // +0x60
    Quaternion inheritRotation;                  // +0x70
    Quaternion previousInheritRotationConjugate; // +0x80
};

class ObjectNodeEmitter;

class EmitterUpdateTask : public Multithreading::Task
{
  public:
    // Inline: built at 0x005420B4 by Task(1), then the vftable and the emitter at
    // +0x18.
    EmitterUpdateTask(ObjectNodeEmitter *e) : Task(1), emitter(e)
    {
    }
    virtual int Execute(float dt);
    ObjectNodeEmitter *emitter;
};
} // namespace GraphicsStructures
