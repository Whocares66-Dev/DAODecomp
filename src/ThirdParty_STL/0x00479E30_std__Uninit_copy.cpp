#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
namespace Online {
class HttpRecord {
public:
    HttpRecord(const HttpRecord& other);
    ~HttpRecord();
    unsigned char unk00;
    int unk04;
    std::wstring name08;
    std::wstring name24;
};
}
struct OnlineRec40A : Online::HttpRecord { ~OnlineRec40A() {} };

// FUNCTION: 0x00479E30 std::_Uninit_copy<OnlineRec40A*,OnlineRec40A*>
void* g_0_0 = (void*)(OnlineRec40A*(*)(OnlineRec40A*,OnlineRec40A*,OnlineRec40A*,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<OnlineRec40A*,OnlineRec40A*>;
void* g_0_1 = (void*)(OnlineRec40A*(*)(OnlineRec40A*,OnlineRec40A*,OnlineRec40A*,std::allocator<OnlineRec40A>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<OnlineRec40A*,OnlineRec40A*,std::allocator<OnlineRec40A>>;
void* g_0_2 = (void*)(OnlineRec40A*(*)(OnlineRec40A*,OnlineRec40A*,OnlineRec40A*,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<OnlineRec40A*,OnlineRec40A*>;
void* g_0_3 = (void*)(OnlineRec40A*(*)(OnlineRec40A*,OnlineRec40A*,OnlineRec40A*,std::allocator<OnlineRec40A>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_copy<OnlineRec40A*,OnlineRec40A*,std::allocator<OnlineRec40A>>;
