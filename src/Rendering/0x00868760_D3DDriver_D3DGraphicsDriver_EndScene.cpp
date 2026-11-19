namespace D3DDriver {
class D3DStateCache {
public:
    int pad0[1];
    void Flush(int unused);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;
    int pad1[(0x1ac - 0x104) / 4];
    D3DStateCache stateCache;
    int pad2[(0x735c - 0x1b0) / 4];
    bool inScene;
    void EndScene();
};
}

// FUNCTION: 0x00868760
void D3DDriver::D3DGraphicsDriver::EndScene()
{
    if (inScene) {
        stateCache.Flush(0);
        void* dev = device;
        ((void (__stdcall*)(void*))(*(void***)dev)[0xa8 / 4])(dev);
        inScene = false;
    }
}
