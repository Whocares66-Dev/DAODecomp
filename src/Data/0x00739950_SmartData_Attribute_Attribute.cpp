#include "SmartData/IAttribute.h"

namespace std {
template<> vector<unsigned int>::vector() {}
template<> vector<unsigned int>::vector(const vector<unsigned int>& other);
template<> vector<unsigned int>::~vector();
}

namespace SmartData {
class Attribute {
public:
    Attribute(const Attribute& other);
    volatile int pad00;
    int pad04;
    int unk08;
    std::vector<unsigned int> vec0C;
};
}

// FUNCTION: 0x00739950
SmartData::Attribute::Attribute(const Attribute& other) : pad00(0xaddcfc)
{
    ((std::vector<unsigned int>*)((char*)this + 0xc))->std::vector<unsigned int>::vector(*(std::vector<unsigned int>*)((char*)&other + 0xc));
    unk08 = 0;
    *(volatile int*)((char*)this + 4) = 0xade300;
    *(volatile int*)((char*)this + 0) = 0xb1b454;
    *(volatile int*)((char*)this + 4) = 0xb1b440;
}


