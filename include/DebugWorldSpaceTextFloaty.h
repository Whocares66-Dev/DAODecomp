#pragma once
#include "Floaty.h"
class CCObject;
struct DebugWorldSpaceTextFloatyData
{
    float x, y, z;
    DebugWorldSpaceTextFloatyData() : x(0), y(0), z(0)
    {
    }
};
class DebugWorldSpaceTextFloaty : public Floaty
{
  public:
    DebugWorldSpaceTextFloaty();
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, CCObject *target, unsigned int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);

  private:
    int pad4C;
    DebugWorldSpaceTextFloatyData worldPosition;
    int pad1;
    std::wstring text;
};
