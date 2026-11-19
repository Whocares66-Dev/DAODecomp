// Candidate for 0x00402C30 Input::DeviceStates::Get.

namespace Input {
class DeviceStates {
public:
    DeviceStates();
    ~DeviceStates() throw() {}
    static void* Get();
};
}

// FUNCTION: 0x00402C30
void* Input::DeviceStates::Get()
{
    static Input::DeviceStates s_instance;
    return &s_instance;
}
