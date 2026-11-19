namespace D3DDriver {
class D3DGraphicsCapabilitiesDriver {
public:
    virtual ~D3DGraphicsCapabilitiesDriver();
    virtual void OnDeviceReset(int* target);
    int pad0[(0xc) / 4 - 1];
    char caps[0x130];
    unsigned char unk13C[0x13c - 0xc - 0x130];
};
}

// FUNCTION: 0x0086E070
void D3DDriver::D3DGraphicsCapabilitiesDriver::OnDeviceReset(int* target)
{
    if (*(unsigned char*)((char*)this + 0x13c) != 0) {
        typedef void (__stdcall *Fn)(int*, void*);
        ((Fn)((void**)*(void**)target)[7])(target, (void*)((char*)this + 0xc));
    }
}
