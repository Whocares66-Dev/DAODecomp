#include "SmartData/IAttribute.h"
#include <vector>

template<> std::vector<unsigned int>::vector(const std::vector<unsigned int>& other);
template<> std::vector<unsigned int>::~vector();

namespace SmartData {
inline IAttribute::~IAttribute() { *(int*)this = 0; }

class __declspec(novtable) Attribute : public IAttribute {
public:
    Attribute(const Attribute& other);
    ~Attribute() {}
    int pad04;
    int unk08;
    std::vector<unsigned int> vec;
};
}

// FUNCTION: 0x005D9540
SmartData::Attribute::Attribute(const Attribute& other) : vec(other.vec)
{
    unk08 = 0;
    *(volatile int*)((char*)this + 4) = 0xade300;
    *(int*)this = 0xb006dc;
    pad04 = 0xb006c8;
}

