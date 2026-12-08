#pragma once
#include "Floaty.h"
#include "Math/Vector4f.h"
class CCObject;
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
    Math::Vector4f worldPosition; // +0x50 (16-aligned: FloatyPool::Grow 0x0063DB60 allocates 0x80 per floaty)
    ECBase::ECString text;
};
