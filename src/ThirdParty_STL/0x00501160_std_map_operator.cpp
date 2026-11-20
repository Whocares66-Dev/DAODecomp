#include <map>
#include <utility>
namespace Math { struct VectorUA4f { float v[4]; VectorUA4f(const void* src); VectorUA4f& operator=(const VectorUA4f&); }; }

struct ExtMap : std::map<unsigned int, Math::VectorUA4f> {
    unsigned int defaultKey;
    Math::VectorUA4f defaultValue;
    ExtMap& operator=(const ExtMap& o);
};

// FUNCTION: 0x00501160
ExtMap& ExtMap::operator=(const ExtMap& o)
{
    if (this != &o) {
        std::map<unsigned int, Math::VectorUA4f>::operator=(o);
        defaultKey = o.defaultKey;
        defaultValue.Math::VectorUA4f::VectorUA4f(&o.defaultValue);
    }
    return *this;
}

