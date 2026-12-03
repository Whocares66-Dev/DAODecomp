#include "EffectMatcherVector.h"

class EffectFilter : public EffectMatcherVector
{
  public:
    EffectFilter(int param1, int param2, unsigned char param3);
};

// From src/Scripting/0x006741E0_ScriptBackend_MakeEffectFilter.cpp
// FUNCTION: 0x006741E0
EffectFilter::EffectFilter(int param1, int param2, unsigned char param3) : EffectMatcherVector(0)
{
    EffectMatcher rec;
    rec.fn = (void *)param1;
    rec.arg = param2;
    *(unsigned char *)&rec.flag = param3;
    PushBack(&rec);
}
