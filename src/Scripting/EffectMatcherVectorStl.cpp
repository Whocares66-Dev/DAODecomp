#include "PCH/ScriptingPCH.h"
#include "EffectMatcherVector.h"

// The effect matcher vector's out-of-line STL instantiations (a separate unit:
// EffectMatcherVector.cpp calls the vector's size out of line).
// FUNCTION: 0x006709D0 std::vector<EffectMatcher>::insert
template std::vector<EffectMatcher>::iterator std::vector<EffectMatcher>::insert(iterator, const EffectMatcher &);

// FUNCTION: 0x00670A80 std::vector<EffectMatcher>::push_back
template void std::vector<EffectMatcher>::push_back(const EffectMatcher &);

template <> inline ECBase::ECDynArray<EffectMatcher>::ECDynArray(const EffectMatcher *, unsigned int)
{
}

// FUNCTION: 0x00670B20 EffectMatcherVector::EffectMatcherVector
EffectMatcherVector::EffectMatcherVector(unsigned int count)
    : ECBase::ECDynArray<EffectMatcher>(static_cast<const EffectMatcher *>(0), 0)
{
    if (count > 0)
    {
        this->resize(count, EffectMatcher());
    }
}

// Folded identically with EffectMatcherVector::EffectMatcherVector(unsigned int) at 0x00670B20.
template ECBase::ECDynArray<EffectMatcher>::ECDynArray(unsigned int);
