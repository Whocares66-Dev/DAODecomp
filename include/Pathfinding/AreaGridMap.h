#pragma once
#include "Map.h"
#include "Gff4/StructReader.h"
#include <string.h>

namespace Pathfinding
{
struct AreaGridKey
{
    unsigned int v[3];
    ~AreaGridKey()
    {
    }
};
class Grid;
class AreaGridEntry
{
  public:
    AreaGridEntry(Gff4::StructReader reader, bool loadAbstraction, void *extra);
    void Load(Gff4::StructReader key, bool loadAbstraction, void *extra); // 0x00A48900
    ~AreaGridEntry();
    Grid *grid;
    int areaId;
    int gridFlags;
};
} // namespace Pathfinding

namespace Pathfinding
{
class AreaGridMap : public Map<int, AreaGridEntry *>
{
  public:
    AreaGridMap();
    ~AreaGridMap();
    void Clear();
    AreaGridEntry *Find(int key);
    bool RemoveAreaGrid(int key);
    bool AddAreaGrid(int areaId, unsigned int s0, Gff4::StructReader reader, void *extra);
    void EraseAreaGrid(int *key);
};
} // namespace Pathfinding
