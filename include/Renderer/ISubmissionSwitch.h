#pragma once

namespace Renderer
{
class SubmissionStage;
class ISubmissionSwitch
{
  public:
    ISubmissionSwitch()
    {
    }
    virtual ~ISubmissionSwitch()
    {
    }
    virtual bool IsEnabled();
    virtual int vf08() = 0;
    static ISubmissionSwitch *Create(int type);
    SubmissionStage *owner; // +0x04: the stage this switch gates (SubmissionStage::SetCondition)
};
} // namespace Renderer
