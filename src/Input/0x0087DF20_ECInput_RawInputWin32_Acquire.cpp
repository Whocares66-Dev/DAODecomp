// Candidate for 0x0087DF20 ECInput::RawInputWin32::Acquire.

namespace ECInput {

struct RawDeviceVtbl {
    void* slot[7];
    int (__stdcall* acquire)(void* self);
};

struct RawDevice {
    RawDeviceVtbl* vtbl;
};

class RawInputWin32 {
public:
    bool Acquire();
    char pad0[0x20];
    RawDevice* device20;
    RawDevice* device24;
};

}

// FUNCTION: 0x0087DF20
bool ECInput::RawInputWin32::Acquire()
{
    bool ok = true;
    if (device20 != 0) {
        if (device20->vtbl->acquire(device20) != 0) {
            ok = false;
        }
    }
    if (device24 != 0) {
        if (device24->vtbl->acquire(device24) != 0) {
            return false;
        }
    }
    return ok;
}
