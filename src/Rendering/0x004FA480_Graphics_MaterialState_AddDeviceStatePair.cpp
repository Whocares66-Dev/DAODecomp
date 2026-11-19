// Candidate for 0x004FA480 Graphics::MaterialState::AddDeviceStatePair. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template <class T>
struct vector {
    void push_back(T value);
};
}

namespace Graphics {
struct MaterialState {
    char pad0[0x28];
    std::vector<void*> deviceStates;

    void AddDeviceStatePair(void* pair);
};
}

// FUNCTION: 0x004FA480
void Graphics::MaterialState::AddDeviceStatePair(void* pair)
{
    deviceStates.push_back(pair);
}
