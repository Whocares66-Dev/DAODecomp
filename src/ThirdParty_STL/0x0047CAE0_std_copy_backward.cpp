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

struct OnlineRec24 { int d[6]; bool operator==(const OnlineRec24& o) const { return d[0]==o.d[0]; } bool operator<(const OnlineRec24& o) const { return d[0]<o.d[0]; } };
namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int extra) { (void)extra; return std::copy_backward(first,last,result); } }
// FUNCTION: 0x0047CAE0 std::copy_backward<OnlineRec24*,OnlineRec24*>
template OnlineRec24* std::copy_backward<OnlineRec24*, OnlineRec24*>(OnlineRec24*, OnlineRec24*, OnlineRec24*, int);
