#include <memory>
#include <string>
class LockerUploadRequest {
public:
    int unk0, unk4;
    std::wstring name8, name24, name40;
    int unk5C, unk60;
    unsigned char unk64, unk65, unk66;
    LockerUploadRequest(const LockerUploadRequest& other);
    ~LockerUploadRequest();
};
struct OnlineRec68 {
    LockerUploadRequest request;
    bool operator==(const OnlineRec68& o) const { return this == &o; }
    bool operator<(const OnlineRec68& o) const { return this < &o; }
};
// FUNCTION: 0x00492000 std::_Uninit_copy<OnlineRec68*,OnlineRec68*>
template OnlineRec68* std::_Uninit_copy(OnlineRec68*, OnlineRec68*, OnlineRec68*, std::allocator<OnlineRec68>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
