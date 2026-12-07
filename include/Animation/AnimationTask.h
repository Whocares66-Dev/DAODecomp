#pragma once

namespace GraphicsStructures
{
class Object;
}

#include "Multithreading/Task.h"

namespace Animation
{
class AnimationTask : public Multithreading::Task
{
  public:
    virtual int Execute(float unused); // override slot 2, matched, 0x008154D0
    virtual const wchar_t *GetName();  // new slot 5, matched, 0x008154C0
    AnimationTask(GraphicsStructures::Object *object);
    GraphicsStructures::Object *object; // +0x18
};
} // namespace Animation
