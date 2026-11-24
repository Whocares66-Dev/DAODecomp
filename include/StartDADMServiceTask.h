#pragma once
#include "Multithreading/Task.h"


class DADM {
public:
    bool StartService();
};

class StartDADMServiceTask : public Multithreading::Task {
public:
    StartDADMServiceTask(DADM* service);
    virtual int Execute(float arg);
    DADM* dadm;
    unsigned char started;
};


