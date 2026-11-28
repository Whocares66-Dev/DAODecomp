#pragma once
#include "GraphicsStructures/ConstructTask.h"

#include "VC8StringOperations.h"

namespace Multithreading
{
class Event;
}

namespace GraphicsStructures
{
class ConstructCrustObjectTask : public ConstructTask
{
  public:
    Multithreading::Event *unk1C;
    std::wstring first;
    std::wstring second;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    ConstructCrustObjectTask();
    virtual ~ConstructCrustObjectTask();
    virtual int Execute(float timeout);
};
} // namespace GraphicsStructures
