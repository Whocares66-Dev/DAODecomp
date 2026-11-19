namespace D3DDriver {
class D3DStateCache {
public:
    void FUN_0086F420();
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;
    int pad1[(0x1ac - 0x104) / 4];
    D3DStateCache stateCache;
    int pad2[(0x735c - 0x1b0) / 4];
    bool inScene;
    void BeginScene();
};
}

// FUNCTION: 0x00868730
void D3DDriver::D3DGraphicsDriver::BeginScene()
{
    if (!inScene) {
        void* dev = device;
        ((int (__stdcall*)(void*))(*(void***)dev)[0xa4 / 4])(dev);
        inScene = true;
    }
    stateCache.FUN_0086F420();
}
