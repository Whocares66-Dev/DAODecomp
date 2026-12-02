#include <windows.h>
#include <shlobj.h>
#undef CreateDirectory
#include "CClientOptions.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// The standard-library members CClientOptionsCtor.cpp calls out of line (declared there without a body).

// FUNCTION: 0x005E7D80 std::vector<ECBase::ECDynArray<ECBase::ECString>>::resize
template __declspec(noinline) void std::vector<ECBase::ECDynArray<ECBase::ECString> >::resize(std::vector<ECBase::ECDynArray<ECBase::ECString> >::size_type);
