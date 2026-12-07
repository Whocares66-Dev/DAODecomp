#pragma once
class Command;
class CCObject;

class CCommandController
{
  public:
    virtual ~CCommandController()
    {
    }
    virtual void Initialize() = 0;
    virtual int Start(CCObject *object, Command *command) = 0;
    virtual int End(CCObject *object, Command *command, int result, int extra) = 0;
};
