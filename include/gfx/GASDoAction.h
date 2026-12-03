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

    void Read(GFxStream *inArg)
    {
        pBuf = *new GASActionBufferData();
        pBuf->Read(inArg);
    }

    virtual void Execute(GFxSprite *mArg)
    {
        if (pBuf && !pBuf->IsNull())
        {
            GPtr<GASActionBuffer> buffVar = *new GASActionBuffer(mArg->GetASEnvironment()->GetSC(), pBuf);
            mArg->AddActionBuffer(buffVar.GetPtr());
        }
    }

    virtual void ExecuteWithPriority(GFxSprite *mArg, GFxActionPriority::Priority rioArg)
    {
        if (pBuf && !pBuf->IsNull())
        {
            GPtr<GASActionBuffer> buffVar = *new GASActionBuffer(mArg->GetASEnvironment()->GetSC(), pBuf);
            mArg->AddActionBuffer(buffVar.GetPtr(), rioArg);
        }
    }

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

    virtual void Execute(GFxSprite *mArg)
    {
        if (pBuf && !pBuf->IsNull())
        {
            GPtr<GASActionBuffer> buffVar = *new GASActionBuffer(mArg->GetASEnvironment()->GetSC(), pBuf);
            mArg->AddActionBuffer(buffVar.GetPtr(), GFxMovieRoot::AP_InitClip);
        }
    }

    virtual bool IsActionTag() const
    {
        return false;
    }
};

#endif
