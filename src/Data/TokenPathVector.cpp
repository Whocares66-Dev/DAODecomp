#include "SmartData/TokenManager.h"
#include "SmartData/Attribute.h"
#include "SmartData/MemberIterator.h"
#include <vector>
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenPath.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// The standard-library members TokenManager.cpp calls out of line (declared there without a body).

// FUNCTION: 0x005C6BD0 std::vector<SmartData::TokenPath>::push_back
template __declspec(noinline) void std::vector<SmartData::TokenPath>::push_back(const SmartData::TokenPath &);
