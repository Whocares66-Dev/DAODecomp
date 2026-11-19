namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

struct unk_8byte {
    int value;
    float distance;
};

class ILayoutPolicy {
public:
    ILayoutPolicy() : unk4(2) {}
    virtual ~ILayoutPolicy();
    virtual void Decide() = 0;
    int unk4;
};

class CCameraFixedPolicy : public ILayoutPolicy {
public:
    CCameraFixedPolicy();
    virtual ~CCameraFixedPolicy();
    virtual void Decide();

    std::vector<unk_8byte> thresholds;
};

// FUNCTION: 0x005CB9B0
CCameraFixedPolicy::CCameraFixedPolicy() : thresholds(0) {
}
