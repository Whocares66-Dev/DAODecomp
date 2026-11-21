#include <vector>

class Resource;
class Resources {
public:
    Resources();
    Resources(const Resources&);
    Resources& operator=(const Resources&);
    ~Resources() { Release(); }
    void Release();
    Resource* resource;
};

template<> void std::vector<Resources>::resize(unsigned int, Resources);
template<> void std::vector<Resources>::_Tidy();

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}

// The empty-vector base and conditional resize follow the known ECDynArray count wrapper.
// FUNCTION: 0x00577F50
template<> ECBase::ECDynArray<Resources>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count, Resources());
}
