namespace std {
class vector {
public:
    vector(const vector& other);
    ~vector();
    int pad[4];
};
}

namespace SmartData {
class IAttribute {
public:
    IAttribute() { *(int*)this = 0xaddcfc; }
    ~IAttribute() { vp = 0; }
    int vp;
};

class Attribute : public IAttribute {
public:
    Attribute(const Attribute& other);
    ~Attribute() {}
    int pad04;
    int unk08;
    std::vector vec;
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
