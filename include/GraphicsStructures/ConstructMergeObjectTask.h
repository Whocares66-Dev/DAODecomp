#pragma once
#include <string>

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Task.h"
namespace GraphicsStructures {
class ConstructTask : public Multithreading::Task {
public:
    ConstructTask(int kind) : Multithreading::Task(kind) { unk18 = 0; }
    int unk18;
};
class ConstructMergeObjectTask : public ConstructTask {
public:
    ConstructMergeObjectTask();
    ConstructMergeObjectTask(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames, const std::wstring& nameArg, int limit, int pool, int w0, int w1, int w2);
    virtual ~ConstructMergeObjectTask();
    virtual int Execute(float timeout);
    void Reset(void* event, const ECBase::ECDynArray<ECBase::ECString>& partNames, const std::wstring& name, int limit, int pool, int w0, int w1, int w2);
private:
    void* unk1C;
    ECBase::ECDynArray<ECBase::ECString>* unk20;
    std::wstring name;
    int unk40, unk44, unk48, unk4C, unk50;
};
}

