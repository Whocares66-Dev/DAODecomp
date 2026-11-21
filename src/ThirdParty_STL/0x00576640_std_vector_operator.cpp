#include <vector>
#include <string>
struct MeshLightmapRecord {
    std::wstring a;
    int d[4];
    std::wstring b;
    MeshLightmapRecord& operator=(const MeshLightmapRecord& o) {
        a = o.a;
        for (int i = 0; i < 4; ++i) d[i] = o.d[i];
        b = o.b;
        return *this;
    }
    bool operator==(const MeshLightmapRecord& o) const { return d[0] == o.d[0]; }
    bool operator<(const MeshLightmapRecord& o) const { return d[0] < o.d[0]; }
};
// FUNCTION: 0x00576640 std::vector<MeshLightmapRecord>::operator=
template class std::vector<MeshLightmapRecord>;
