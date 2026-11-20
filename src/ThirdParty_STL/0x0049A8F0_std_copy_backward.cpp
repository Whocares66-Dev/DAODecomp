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
struct Offer { int d[93]; Offer& operator=(const Offer& o) { for (int i=0;i<93;++i) d[i]=o.d[i]; return *this; } bool operator==(const Offer& o) const { return d[0]==o.d[0]; } bool operator<(const Offer& o) const { return d[0]<o.d[0]; } };
namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int extra) { (void)extra; return std::copy_backward(first,last,result); } }
// FUNCTION: 0x0049A8F0 std::copy_backward<Offer*,Offer*>
template Offer* std::copy_backward<Offer*, Offer*>(Offer*, Offer*, Offer*, int);
