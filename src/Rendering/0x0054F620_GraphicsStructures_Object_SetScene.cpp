// Candidate for 0x0054F620 GraphicsStructures::Object::SetScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance;
}

namespace GraphicsStructures {
class Object {
public:
    void SetScene(Graphics::ISceneInstance* scene);
private:
    int pad0[0x25c / 4];
    Graphics::ISceneInstance* scene;
};
}

// FUNCTION: 0x0054F620
void GraphicsStructures::Object::SetScene(Graphics::ISceneInstance* scene)
{
    this->scene = scene;
}
