#include "ECResMan/RIMLoadTask.h"

namespace ECResMan
{
class ResMan
{
  public:
    void FinishRimLoad(void *source, int a, int b);
};
} // namespace ECResMan

namespace ECResMan
{
ResMan *Manager();
}

// From src/Resources/0x004C5400_ECResMan_RIMLoadTask_RIMLoadTask.cpp
// FUNCTION: 0x004C5400
ECResMan::RIMLoadTask::RIMLoadTask(void *source, int a, int b) : Multithreading::Task(5)
{
    this->source = source;
    this->a = a;
    this->b = b;
}

// From src/Resources/0x004C8520_ECResMan_RIMLoadTask_Execute.cpp
// FUNCTION: 0x004C8520
int ECResMan::RIMLoadTask::Execute(float)
{
    ResMan *r = Manager();
    r->FinishRimLoad(this->source, this->a, this->b);
    delete this;
    return 3;
}
