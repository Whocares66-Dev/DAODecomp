#include <vector>
#include <string>
class LockerUploadRequest {
public:
    int unk0, unk4;
    std::wstring name8, name24, name40;
    int unk5C, unk60;
    unsigned char unk64, unk65, unk66;
    ~LockerUploadRequest();
};
struct OnlineRec68 {
    LockerUploadRequest request;
    bool operator==(const OnlineRec68& o) const { return this == &o; }
    bool operator<(const OnlineRec68& o) const { return this < &o; }
};
// FUNCTION: 0x00493AA0 std::vector<OnlineRec68>::resize
template class std::vector<OnlineRec68>;
