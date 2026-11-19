namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;
    void CopyBackBufferToSurface(void* target, int index);
};
}

// FUNCTION: 0x00869900
void D3DDriver::D3DGraphicsDriver::CopyBackBufferToSurface(void* target, int index)
{
    void* surface = target;
    if (surface) {
        ((int (__stdcall*)(void*, unsigned int, int, unsigned int, void**))(*(void***)device)[0x48 / 4])(device, 0, index, 0, &target);
        void* dst = ((void* (__thiscall*)(void*))(*(void***)surface)[0x1c / 4])(surface);
        ((int (__stdcall*)(void*, void*, void*, void*, void*, unsigned int))(*(void***)device)[0x88 / 4])(device, target, 0, dst, 0, 0);
        ((int (__stdcall*)(void*))(*(void***)target)[8 / 4])(target);
    }
}
