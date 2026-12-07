#pragma once

// Free functions defined in CRoom.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace EC
{
void GetRoomResourceSizes(int, ::ECBase::ECString *, bool, int *, int *);
} // namespace EC
