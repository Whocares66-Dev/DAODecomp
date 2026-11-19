// Candidate for 0x0054F630 GraphicsStructures::Object::IsInScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object {
public:
    bool IsInScene(void* scene);
private:
    int pad0[0x254 / 4];
    void* scene;
};
}

// FUNCTION: 0x0054F630
bool GraphicsStructures::Object::IsInScene(void* scene)
{
    return scene == this->scene;
}
