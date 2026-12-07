#pragma once

// Free functions defined in CItem.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace Items
{
::ECBase::ECString GetVariationModelName(int, int);
} // namespace Items

namespace Items
{
unsigned int MaskToSlot(unsigned int);
} // namespace Items
