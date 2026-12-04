#pragma once

class CCommandController
{
  public:
    virtual ~CCommandController()
    {
    }
    virtual void Initialize() = 0;
    virtual int Start(void *object, void *command) = 0;
    virtual int End(void *object, void *command, int result, int extra) = 0;
};
