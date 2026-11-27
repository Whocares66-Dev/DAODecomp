namespace Pathfinding {
class Grid {
public:
  int pad[0x18];
  Grid();
};

struct AreaGridKey {
  unsigned int s0, s1, s2, s3;
};

class AreaGridEntry {
public:
  Grid *grid;
  int areaId;
  AreaGridEntry(unsigned int s0, unsigned int s1, unsigned int s2,
                unsigned int s3, bool loadAbstraction, void *extra);
  void Load(AreaGridKey key, bool loadAbstraction, void *extra);
};
} // namespace Pathfinding

// FUNCTION: 0x00A48D90
Pathfinding::AreaGridEntry::AreaGridEntry(unsigned int s0, unsigned int s1,
                                          unsigned int s2, unsigned int s3,
                                          bool loadAbstraction, void *extra) {
  grid = new Pathfinding::Grid();
  Load(*(Pathfinding::AreaGridKey *)&s0, loadAbstraction, extra);
}
