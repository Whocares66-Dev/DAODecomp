namespace DirtySDK {
    void __cdecl NetConnIdleDel(void* callback, void* data);
    void __cdecl ProtoHttpDestroy(void* client);
}
namespace FESL {
    void __cdecl Free(void* memory, unsigned tag, unsigned size);
}
void FUN_00A1E240(unsigned* param_1);

// FUNCTION: 0x00A1D850
void FUN_00A1D850(unsigned* param_1)
{
    DirtySDK::NetConnIdleDel((void*)0x00A1D5F0, param_1);
    DirtySDK::ProtoHttpDestroy((void*)param_1[0]);
    FUN_00A1E240((unsigned*)param_1[1]);
    FESL::Free(param_1, 0x6c636b72, param_1[2]);
}

