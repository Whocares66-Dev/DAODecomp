struct Guard {
    Guard() {}
    ~Guard();
};

namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter() {}
    virtual void Reset();
    int unk4;
    float f8, fC, f10, f14, f18, f1C;
    int i20, i24, i28, i2C;
    float f30;
    int i34, i38, i3C;
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void resize(unsigned int n);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

// FUNCTION: 0x005D1DA0
std::vector<Math::CollisionOutputParameter>::vector(unsigned int count)
    : first(0), last(0), end(0)
{
    if (count > 0) {
        resize(count);
    }
}
