// Candidate for 0x005D8240 CClientExoApp::ReleaseTimeScale.

namespace std {
template <class T>
struct vector {
    char pad0[0x10];
    bool empty();
};
}

namespace Core {
template <class T>
struct VectorOps {
    bool VectorContains(T* value);
    void VectorRemoveValue(void* value);
};
}

class CClientExoApp {
public:
    char pad0[0x2DC];
    std::vector<unsigned int> timeScaleHolds;
    void SetTimeScale(float scale, float duration, int unk);
    void ReleaseTimeScale(unsigned int id);
};

// FUNCTION: 0x005D8240
void CClientExoApp::ReleaseTimeScale(unsigned int id)
{
    Core::VectorOps<unsigned int>* ops = (Core::VectorOps<unsigned int>*)&timeScaleHolds;
    if (ops->VectorContains(&id)) {
        ops->VectorRemoveValue(&id);
        if (timeScaleHolds.empty()) {
            SetTimeScale(1.0f, 0.0f, -1);
        }
    }
}
