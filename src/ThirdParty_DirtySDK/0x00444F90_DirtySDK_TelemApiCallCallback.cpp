#include "DirtySDK/TelemApi.h"

namespace DirtySDK {

struct TelemCallback {
    void (*func)(TelemApiRef*, void*);
    void* userData;
};

struct TelemApiRef {
    char pad0[0x650];
    TelemCallback callbacks[4];
};

// FUNCTION: 0x00444F90
static void TelemApiCallCallback(TelemApiRef* ref, int index) {
    if (ref->callbacks[index].func != 0) {
        ref->callbacks[index].func(ref, ref->callbacks[index].userData);
    }
}

int TelemApiControl(TelemApiRef* ref, int selector, int value, const char* text) {
    TelemApiCallCallback(ref, selector);
    return value;
}

}
