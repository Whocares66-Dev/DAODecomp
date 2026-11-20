namespace FESL {
void Free(void* ptr, unsigned int tag, unsigned int size);
}
namespace DirtySDK {
void ProtoSSLDestroy(void* proto);
// FUNCTION: 0x00446110
void ProtoAriesDestroy(void** state) {
    if (*state != 0) {
        ProtoSSLDestroy(*state);
    }
    FESL::Free(state, 0x70617269, (unsigned int)state[1]);
}
}
