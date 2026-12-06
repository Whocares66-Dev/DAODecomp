#ifndef INC_GASDOACTION_H
#define INC_GASDOACTION_H

#include "GFxAction.h"
#include "GFxPlayerImpl.h"
#include "GFxSprite.h"
#include "GFxStream.h"

// The DoAction / DoInitAction tags: execute tags holding one action buffer.
class GASDoAction : public GASExecuteTag
{
  public:
    GPtr<GASActionBufferData> pBuf;

    void Read(GFxStream *inArg);

    virtual void Execute(GFxSprite *mArg);

    virtual void ExecuteWithPriority(GFxSprite *mArg, GFxActionPriority::Priority rioArg);

    virtual bool IsActionTag() const
    {
        return true;
    }
};

class GASDoInitAction : public GASDoAction
{
    GASDoInitAction(const GASDoInitAction &)
    {
    }
    GASDoInitAction &operator=(const GASDoInitAction &)
    {
        return *this;
    }

  public:
    GASDoInitAction()
    {
    }

    virtual void Execute(GFxSprite *mArg);

    virtual bool IsActionTag() const
    {
        return false;
    }
};

#endif
