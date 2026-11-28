namespace std
{
template <class T> struct vector
{
    void push_back(const T &value);
};
} // namespace std

namespace Graphics
{
struct DeviceStatePair
{
    unsigned first;
    unsigned second;
};

struct Graphics
{
    unsigned ParseDeviceStateName(void *name);
    unsigned ParseDeviceStateValue(void *value);
};

struct MaterialState : Graphics
{
    char pad0[0x28];
    std::vector<DeviceStatePair> deviceStates;

    void AddDeviceState(void *name, void *value);
};
} // namespace Graphics

// FUNCTION: 0x004FA430
void Graphics::MaterialState::AddDeviceState(void *name, void *value)
{
    unsigned state = ParseDeviceStateName(name);
    DeviceStatePair p;
    p.first = state;
    p.second = ParseDeviceStateValue(value);
    if (state != 0xffffffff && p.second != 0xffffffff)
    {
        deviceStates.push_back(p);
    }
}
