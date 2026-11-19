// Candidate for 0x00745DF0 CClientExoApp::AcquireTimeScale.

namespace std {
template <class T>
struct vector {
    void push_back(const T& value);
};
}

class CClientExoApp {
public:
    char pad0[0x2dc];
    std::vector<unsigned int> timeScaleHolds;

    void AcquireTimeScale(unsigned int creatureId);
};

// FUNCTION: 0x00745DF0
void CClientExoApp::AcquireTimeScale(unsigned int creatureId)
{
    timeScaleHolds.push_back(creatureId);
}
