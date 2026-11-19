namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;
    bool Present();
};
}

// FUNCTION: 0x00868400
bool D3DDriver::D3DGraphicsDriver::Present()
{
    void* dev = device;
    int hr = ((int (__stdcall*)(void*, int, int, int, int))(*(void***)dev)[0x44 / 4])(dev, 0, 0, 0, 0);
    if (hr == 0x88760868)
        return false;
    return true;
}
