#pragma once
#include "Map.h"
#include "Gff4/StructReader.h"

namespace Pathfinding
{
class Grid;
class AreaGridEntry
{
  public:
    AreaGridEntry(Gff4::StructReader reader, bool loadAbstraction, const wchar_t *name);
    void Load(Gff4::StructReader root, bool loadAbstraction, const wchar_t *name); // 0x00A48900
    ~AreaGridEntry();
    Grid *grid;    // +0x00
    int areaId;    // +0x04
    int gridFlags; // +0x08
};

class AreaGridMap : public Map<int, AreaGridEntry *>
{
  public:
    AreaGridMap();
    ~AreaGridMap();
    void Clear();
    AreaGridEntry *Find(int key);
    bool RemoveAreaGrid(int key);
    bool AddAreaGrid(int areaId, unsigned int gridFlags, Gff4::StructReader reader, const wchar_t *name);
    void EraseAreaGrid(int *key);
};
} // namespace Pathfinding
