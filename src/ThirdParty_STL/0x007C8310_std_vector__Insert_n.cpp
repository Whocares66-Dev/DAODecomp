// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): 0 bytes differ; NAME: 0x007C67C0 std::uninitialized_fill_n<MapTrail*,unsigned_int,MapTrail> cannot be right because the VC8 vector header generates vector<MapTrail>::_Ufill, already matched in src/ThirdParty_STL/0x007C67C0_std_uninitialized_fill_n.cpp. NAME: 0x007C6880 std::_Destroy_range<MapTrail*> cannot be right because the VC8 vector header generates vector<MapTrail>::_Destroy, already matched in src/ThirdParty_STL/0x007C6880_std__Destroy_range.cpp.
#include <vector>
#include <string>
class MapTrailPoint {
public:
    virtual ~MapTrailPoint();
    float x, y;
};
class MapTrail {
public:
    virtual ~MapTrail();
    void* operator=(void*);
    MapTrail();
    MapTrail(const MapTrail&);
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> points;
};
// FUNCTION: 0x007C8310 std::vector<MapTrail>::_Insert_n
template class std::vector<MapTrail>;
