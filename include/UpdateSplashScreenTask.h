#pragma once
#include "Multithreading/Task.h"

namespace Eclipse
{
class IPlatform;
}

class UpdateSplashScreenTask : public Multithreading::Task
{
  public:
    // inline: 0x0040E8CE calls Task::Task(2), stores the vftable 0x00ADE120, then
    // the platform at +0x18
    UpdateSplashScreenTask(Eclipse::IPlatform *p) : Multithreading::Task(2), platform(p)
    {
    }
    virtual int Execute(float dt); // override slot 2, matched, 0x00401ED0
    Eclipse::IPlatform *platform;  // shows, pumps and closes the splash screen
};
