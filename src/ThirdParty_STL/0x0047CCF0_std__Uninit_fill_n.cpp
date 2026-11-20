#include <vector>
namespace Online { struct HttpRecord { int data[16]; HttpRecord(const HttpRecord&); ~HttpRecord(); }; }
typedef Online::HttpRecord OnlineRec40A;
// FUNCTION: 0x0047CCF0 std::_Uninit_fill_n<Online::HttpRecord*,unsigned int,Online::HttpRecord>
void* g = (void*)(void(*)(OnlineRec40A*,unsigned int,const OnlineRec40A&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineRec40A*,unsigned int,OnlineRec40A>;
