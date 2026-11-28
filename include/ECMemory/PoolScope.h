#pragma once

namespace ECMemory
{
class PoolScope
{
  public:
    ~PoolScope();
    int poolId; // +0x0 own, 1 files [type?]; also: int poolId (used, 1 files), ?
                // id (used, 2 files)
};
} // namespace ECMemory
