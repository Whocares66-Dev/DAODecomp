namespace std {
template <class T>
class vector {
public:
    vector() {}
    vector(const vector& other);
    ~vector();
    int pad[4];
};
}

inline void* operator new(unsigned int, void* p) throw() { return p; }

namespace SmartData {
class IAttribute {
public:
    int pad00;
    IAttribute() { *(volatile int*)this = 0xaddcfc; }
};

class Attribute : public IAttribute {
public:
    Attribute(const Attribute& other);
    int pad04;
    int unk08;
    std::vector<unsigned int> vec0C;
};
}

// FUNCTION: 0x00739950
SmartData::Attribute::Attribute(const Attribute& other)
{
    ((std::vector<unsigned int>*)((char*)this + 0xc))->std::vector<unsigned int>::vector(*(std::vector<unsigned int>*)((char*)&other + 0xc));
    unk08 = 0;
    *(volatile int*)((char*)this + 4) = 0xade300;
    *(volatile int*)((char*)this + 0) = 0xb1b454;
    *(volatile int*)((char*)this + 4) = 0xb1b440;
}
