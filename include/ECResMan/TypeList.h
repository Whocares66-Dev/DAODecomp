#pragma once
// The extension array uses a separate specialization from the mutable child names.
// The const qualifier is inferred from distinct push_back bodies (0x004CF5E0 and
// 0x0040AB40) and a separate fallback at 0x00C2BE34.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

namespace ECResMan
{
typedef ECBase::ECDynArray<const ECBase::ECString> TypeList;
} // namespace ECResMan
