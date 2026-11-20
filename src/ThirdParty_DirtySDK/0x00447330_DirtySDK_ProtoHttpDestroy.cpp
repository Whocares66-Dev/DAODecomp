namespace DirtySDK {
void ProtoSSLDestroy(void* ssl);
void ProtoHttpDestroy(int state);
}
namespace FESL {
void Free(void* ptr, unsigned tag, unsigned size);
}
namespace DirtySDK {
// FUNCTION: 0x00447330
void ProtoHttpDestroy(int param_1) {
    int ssl = *(int*)param_1;
    if (ssl != 0) {
        ProtoSSLDestroy((void*)ssl);
    }
    int recv = *(int*)(param_1 + 0x34);
    if (recv != 0) {
        FESL::Free((void*)recv, 0x70687470, *(unsigned*)(param_1 + 0xc));
    }
    FESL::Free((void*)param_1, 0x70687470, *(unsigned*)(param_1 + 0xc));
}
}
