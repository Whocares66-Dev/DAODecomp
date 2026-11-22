#include <algorithm>
#include "MapTrail.h"

namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int extra) { (void)extra; return std::copy_backward(first,last,result); } }
// FUNCTION: 0x007C82E0 std::copy_backward<MapTrail*,MapTrail*>
template MapTrail* std::copy_backward<MapTrail*, MapTrail*>(MapTrail*, MapTrail*, MapTrail*, int);
