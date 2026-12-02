#include "EffectMatcherVector.h"

// The effect matcher vector's out-of-line STL instantiations (a separate unit:
// EffectMatcherVector.cpp calls the vector's size out of line).
// FUNCTION: 0x006709D0 std::vector<EffectMatcher>::insert
template std::vector<EffectMatcher>::iterator std::vector<EffectMatcher>::insert(iterator, const EffectMatcher &);

// FUNCTION: 0x00670A80 std::vector<EffectMatcher>::push_back
template void std::vector<EffectMatcher>::push_back(const EffectMatcher &);

// FUNCTION: 0x00670B20 ECBase::ECDynArray<EffectMatcher>::ECDynArray
template ECBase::ECDynArray<EffectMatcher>::ECDynArray(unsigned int);
