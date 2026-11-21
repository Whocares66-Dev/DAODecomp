#include <vector>
#include <string>
namespace Online {
class HttpRecord {
public:
    HttpRecord();
    HttpRecord(const HttpRecord&);
    ~HttpRecord();
    bool unk00;
    int unk04;
    std::wstring name08;
    std::wstring name24;
};
}
struct OnlineRec40A : Online::HttpRecord {};
namespace std { template<> void _Destroy_range(OnlineRec40A*, OnlineRec40A*, allocator<OnlineRec40A>&, _Nonscalar_ptr_iterator_tag); }
template<> inline void std::vector<OnlineRec40A>::_Destroy(OnlineRec40A* first, OnlineRec40A* last) { std::_Destroy_range(first, last, this->_Alval); }
// FUNCTION: 0x004825D0 std::vector<OnlineRec40A>::_Insert_n
template class std::vector<OnlineRec40A>;



