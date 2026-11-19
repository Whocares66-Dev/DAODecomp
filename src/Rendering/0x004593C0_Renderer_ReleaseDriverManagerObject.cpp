namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    static D3DGraphicsDriverManager* Get();
};
}

class Renderer {
public:
    static void ReleaseDriverManagerObject();
};

// FUNCTION: 0x004593C0
void Renderer::ReleaseDriverManagerObject()
{
    D3DDriver::D3DGraphicsDriverManager::Get()->vfunc6();
}
