#include "Physics/ActorUserRecord.h"  // verified class header (tools/adopt.py)
struct Guard { Guard() {} ~Guard(); };
namespace Physics {  }
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void resize(unsigned int n);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}
// FUNCTION: 0x00827B70 std::vector<Physics::ActorUserRecord>::vector
std::vector<Physics::ActorUserRecord>::vector(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) resize(count);
}
