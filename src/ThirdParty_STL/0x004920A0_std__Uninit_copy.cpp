#include <memory>
namespace std {
class wstring { public: wstring(); wstring(const wstring&); ~wstring(); wchar_t* ptr; unsigned size; unsigned res; };
}
class LockerDownloadRequest {
public:
    LockerDownloadRequest();
    LockerDownloadRequest(const LockerDownloadRequest&);
    ~LockerDownloadRequest();
    int state;
    std::wstring first;
    int pad1[4];
    std::wstring second;
    int pad2[4];
    int unk3C;
    int unk40;
    bool flag44;
};
// FUNCTION: 0x004920A0 std::_Uninit_copy<LockerDownloadRequest*,LockerDownloadRequest*>
template LockerDownloadRequest* std::_Uninit_copy(LockerDownloadRequest*, LockerDownloadRequest*, LockerDownloadRequest*, std::allocator<LockerDownloadRequest>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
