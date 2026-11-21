#include <vector>
class MapTrail {
public:
    virtual ~MapTrail();
    char unk4[0x48];
    bool operator==(const MapTrail& other) const { return this == &other; }
    bool operator<(const MapTrail& other) const { return this < &other; }
};
// FUNCTION: 0x007C6880 std::vector<MapTrail>::_Destroy
template class std::vector<MapTrail>;
