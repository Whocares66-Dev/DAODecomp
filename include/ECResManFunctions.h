#pragma once

// Free functions defined in ECResMan.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace ECResMan
{
::ECBase::ECString GetFileExtension(::ECBase::ECString *);
} // namespace ECResMan
