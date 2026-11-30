#pragma once
#include "Map.h"
#include "Gff4/StructReader.h"
#include <string.h>

namespace Pathfinding
{
struct AreaGridBounds
{
    unsigned int v0, v1, v2, v3;

    // AreaGridEntry forwards these four words as a GFF struct reader.
    operator Gff4::StructReader() const
    {
        Gff4::StructReader reader;
        memcpy(&reader, this, sizeof(reader));
        return reader;
    }
};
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
    AreaGridEntry(AreaGridBounds bounds, bool loadAbstraction, void *extra);
    void Load(Gff4::StructReader key, bool loadAbstraction, void *extra); // 0x00A48900
    ~AreaGridEntry();
    Grid *grid;
    int unk4;
    int unk8;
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
    int Find(int key);
    bool RemoveAreaGrid(int key);
    bool AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void *extra);
    void FUN_00A486B0(int *key);
    void FUN_00842950(AreaGridKey *out, int *key);
};
} // namespace Pathfinding
