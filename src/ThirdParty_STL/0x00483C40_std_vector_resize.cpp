#include <vector>
namespace Online { struct HttpRecord { int data[16]; ~HttpRecord(); }; }
typedef Online::HttpRecord OnlineRec40A;
// FUNCTION: 0x00483C40 std::vector<Online::HttpRecord>::resize
template class std::vector<OnlineRec40A>;
