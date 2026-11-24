#include "../../include/StartDADMServiceTask.h"

// From src/Online/0x004A56C0_StartDADMServiceTask_Execute.cpp
// FUNCTION: 0x004A56C0
int StartDADMServiceTask::Execute(float arg)
{
    if (this->dadm != 0) {
        this->started = this->dadm->StartService();
    }
    delete this;
    return 3;
}

StartDADMServiceTask::StartDADMServiceTask(DADM* service) : Multithreading::Task(4)
{
    dadm = service;
    started = 0;
}
