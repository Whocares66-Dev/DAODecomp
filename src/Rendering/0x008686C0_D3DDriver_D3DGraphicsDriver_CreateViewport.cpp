namespace D3DDriver {
class D3DViewport {
public:
    int pad0[7];
    D3DViewport();
};

class D3DGraphicsDriver {
public:
    int unk0;
    D3DViewport* CreateViewport();
};
}

// FUNCTION: 0x008686C0
D3DDriver::D3DViewport* D3DDriver::D3DGraphicsDriver::CreateViewport()
{
    return new D3DViewport();
}
