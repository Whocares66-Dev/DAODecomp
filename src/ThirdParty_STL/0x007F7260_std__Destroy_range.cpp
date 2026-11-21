#include <vector>
class MapLocationConnection {
public:
    virtual ~MapLocationConnection();
    int unk04, unk08, unk0C;
    bool operator==(const MapLocationConnection& other) const { return this == &other; }
    bool operator<(const MapLocationConnection& other) const { return this < &other; }
};
// FUNCTION: 0x007F7260 std::vector<MapLocationConnection>::_Destroy
template class std::vector<MapLocationConnection>;
