#pragma once

namespace Renderer
{
class SubmissionClass;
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
    SubmissionClass *owner; // +0x04: the class this switch gates (SubmissionClass::SetCondition)
};
} // namespace Renderer
