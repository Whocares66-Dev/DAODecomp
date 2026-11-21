// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00492930 std::_Uninitialized_fill_n<OnlineRec48*,unsigned int,OnlineRec48,std::allocator<OnlineRec48>> cannot be right because the exact VC8 vector header emits std::vector<LockerDownloadRequest>::_Ufill at this call, and the existing matched 0x00492930 source also identifies vector<OnlineRec48>::_Ufill. Zero bytes differ; checker reports one name mismatch at +0x142.
#include <vector>
#include <string>
class LockerDownloadRequest {
public:
    LockerDownloadRequest();
    LockerDownloadRequest(const LockerDownloadRequest&);
    ~LockerDownloadRequest();
    int state;
    std::wstring first;
    int pad1[3];
    std::wstring second;
};
// Inserts copies of a request into a vector.
// FUNCTION: 0x00492F70 std::vector<LockerDownloadRequest>::_Insert_n
template class std::vector<LockerDownloadRequest>;

