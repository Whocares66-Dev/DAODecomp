#pragma once
class CCObject;
// CSubActionController: the abstract base of the sub-action executors (vftable:
// destructor, Initialize, Execute).
class SubAction;

class CSubActionController
{
  public:
    virtual ~CSubActionController();
    virtual void Initialize() = 0;
    virtual int Execute(CCObject *owner, SubAction *subAction) = 0;
};
