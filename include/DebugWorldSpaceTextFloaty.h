#pragma once
#include "Floaty.h"
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"

// sizeof 0x80
class DebugWorldSpaceTextFloaty : public Floaty
{
  public:
    DebugWorldSpaceTextFloaty();
    virtual ~DebugWorldSpaceTextFloaty();
    virtual void Init(bool show, CCObject *target, unsigned int extra);
    virtual bool IsKind(int kind);
    virtual void Update(float dt);

  private:
    Math::Vector4f worldPosition; // +0x50 (16-aligned: FloatyPool::Grow 0x0063DB60 allocates 0x80 per floaty)
    ECBase::ECString text;        // +0x60
};
