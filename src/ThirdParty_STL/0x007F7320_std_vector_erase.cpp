#include <vector>
struct MapLocationConnection {
    virtual ~MapLocationConnection();
    int data[3];
    bool operator==(const MapLocationConnection& o) const { return data[0] == o.data[0]; }
    bool operator<(const MapLocationConnection& o) const { return data[0] < o.data[0]; }
};
// FUNCTION: 0x007F7320 std::vector<MapLocationConnection>::erase
template class std::vector<MapLocationConnection>;
