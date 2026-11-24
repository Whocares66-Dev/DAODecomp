#include "Resource.h"
#include <string>
#pragma auto_inline(off)
#include <vector>
#pragma auto_inline(on)


class ResourceArray {
public:
    std::vector<Resource> vec;
    void Clear(bool destroy);
};


#pragma inline_depth(5)
// FUNCTION: 0x004D0C80
void ResourceArray::Clear(bool destroy)
{
    if (destroy) {
        vec.erase(vec.begin(), vec.end());
        std::vector<Resource>().swap(vec);
        return;
    }
    if (!vec.empty()) {
        vec.resize(0);
    }
}
