namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetDisplayEnumerator();
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void* GetDisplayEnumerator();
};
}

// FUNCTION: 0x005277D0
void* Eclipse::IGraphicsInternal::GetDisplayEnumerator()
{
    return D3DDriver::D3DGraphicsDriverManager::Get()->GetDisplayEnumerator();
}
