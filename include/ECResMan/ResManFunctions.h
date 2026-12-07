#pragma once

// Free functions defined in ResMan.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace ECResMan
{
bool IsValidResourceName(const ::ECBase::ECString &, bool);
} // namespace ECResMan
