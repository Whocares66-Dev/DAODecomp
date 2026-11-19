namespace Physics {
class PhysicsManager {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual bool IsDebugVisualizationEnabled();
    static PhysicsManager* Get();
};

class DebugLineBatch {
public:
    static DebugLineBatch* Get();
    void Draw(void* material, void* context);
};
}

namespace Renderer {
void* __cdecl GetViewState();

class Renderer {
public:
    int pad0[0x28 / 4];
    void* field28;
    void DrawPhysicsDebug();
};
}

// FUNCTION: 0x00459630
void Renderer::Renderer::DrawPhysicsDebug()
{
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    if (mgr->IsDebugVisualizationEnabled()) {
        void* context = ::Renderer::GetViewState();
        Physics::DebugLineBatch::Get()->Draw(field28, context);
    }
}
