#include <vector>
class MapTrail {
public:
    MapTrail();
    virtual ~MapTrail();
    char unk04[0x48];
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool release);
};
}
// FUNCTION: 0x007C88F0
 template<> void ECBase::ECDynArray<MapTrail>::Clear(bool release)
{
    std::vector<MapTrail>& v = *(std::vector<MapTrail>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<MapTrail> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) v.resize(0);
    }
}
