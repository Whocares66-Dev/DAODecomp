#pragma once
#include "Multithreading/Task.h"

#include "VC8StringOperations.h"

namespace Multithreading {
class Event;
}

namespace GraphicsStructures {
class __declspec(novtable) ConstructTask : public Multithreading::Task {
public:
    int unk18;
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
};

class ConstructCrustObjectTask : public ConstructTask {
public:
    Multithreading::Event* unk1C;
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
}
