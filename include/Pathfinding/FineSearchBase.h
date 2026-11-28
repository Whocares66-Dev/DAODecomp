#pragma once
#include "NodeWordTable.h"

namespace Pathfinding
{
class FineSearchBase : public NodeWordTable
{
  public:
    std::vector<unsigned int> heap;
    int heapCount;
    int pops;
    FineSearchBase();
    ~FineSearchBase();
    void Clear();
};
} // namespace Pathfinding
