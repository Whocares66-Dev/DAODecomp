namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

struct unk_8byte {
    int value;
    float distance;
};

class CCameraFixedPolicy {
public:
    char pad0[8];
    std::vector<unk_8byte> thresholds;

    void AddThreshold(int value, float distance);
};

// FUNCTION: 0x005CBA40
void CCameraFixedPolicy::AddThreshold(int value, float distance) {
    unk_8byte t;
    t.distance = distance;
    t.value = value;
    thresholds.push_back(t);
}
