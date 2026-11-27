#include "EffectMatcherVector.h"

// FUNCTION: 0x00672E70
void EffectMatcherVector::PushBackMatcher(void *testFunction, int value,
                                          bool flag) {
  EffectMatchRule rule;
  rule.fn = testFunction;
  rule.value = value;
  rule.flag = flag;
  PushBack(&rule);
}
