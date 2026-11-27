#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include <string.h>

typedef EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue
    ParameterValue;
typedef std::map<ECBase::ECString, ParameterValue> ParameterMap;

template <> ParameterMap::_Nodeptr ParameterMap::_Mybase::_Buynode();
template <>
ParameterMap::iterator ParameterMap::_Mybase::erase(iterator, iterator);

// FUNCTION: 0x007D99B0
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::ParameterSet(
    ParameterValue parameter) {
  char buffer[sizeof(parameter)];
  memcpy(buffer, &parameter, sizeof(parameter));
  memcpy(&value, buffer, sizeof(value));
}

// FUNCTION: 0x007D9A80
EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterSet::~ParameterSet() {}
