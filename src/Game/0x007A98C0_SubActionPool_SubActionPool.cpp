// Candidate for 0x007A98C0 SubActionPool::SubActionPool.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace std {
template <class T>
class vector {
public:
    explicit vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

class SubActionPool {
public:
    SubActionPool(unsigned int count);
    ~SubActionPool();
    void Grow(unsigned int count);
    std::vector<void*> blocks;
    std::vector<void*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x007A98C0
SubActionPool::SubActionPool(unsigned int count)
    : blocks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0) {
        Grow(count);
    }
}
