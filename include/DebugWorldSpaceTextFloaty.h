#pragma once
#include "Floaty.h"
struct DebugWorldSpaceTextFloatyData
{
    float unk50, unk54, unk58;
    DebugWorldSpaceTextFloatyData() : unk50(0), unk54(0), unk58(0)
    {
    }
};
class DebugWorldSpaceTextFloaty : public Floaty
{
  public:
    DebugWorldSpaceTextFloaty();
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, void *target, unsigned int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);

  private:
    int pad4C;
    DebugWorldSpaceTextFloatyData data;
    int pad1;
    std::wstring text;
};
