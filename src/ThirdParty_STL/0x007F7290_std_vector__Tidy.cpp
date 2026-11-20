#include <vector>
struct MapLocationConnection {
    virtual ~MapLocationConnection() {}
    int data[3];
};
// FUNCTION: 0x007F7290 std::vector<MapLocationConnection>::_Tidy
template class std::vector<MapLocationConnection>;
