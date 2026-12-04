#pragma once

namespace Renderer
{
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
    static void *Create(int type);
};
} // namespace Renderer
