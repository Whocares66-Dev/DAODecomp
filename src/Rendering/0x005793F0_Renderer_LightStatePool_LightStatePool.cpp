#include <windows.h>

namespace std {
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int count = 0);
    ~vector();
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive = false, int unused = 0);
    ~Mutex();
};
}

namespace Renderer {
class LightStatePool {
public:
    std::vector<int> items;
    std::vector<unsigned int> freeList;
    int unk20;
    Multithreading::Mutex mutex;

    LightStatePool(unsigned int count);
    bool Grow(unsigned int count);
};
}

// FUNCTION: 0x005793F0
Renderer::LightStatePool::LightStatePool(unsigned int count) : unk20(0)
{
    if (count > 0) {
        Grow(count);
    }
}
