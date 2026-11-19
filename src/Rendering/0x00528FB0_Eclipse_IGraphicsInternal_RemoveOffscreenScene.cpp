// Candidate for 0x00528FB0 Eclipse::IGraphicsInternal::RemoveOffscreenScene. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Core {
class Vector {
public:
    template<class T> void VectorRemoveValue(T& value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void RemoveOffscreenScene(void* scene);
private:
    int pad0[25];
    Core::Vector offscreenScenes;
};
}

// FUNCTION: 0x00528FB0
void Eclipse::IGraphicsInternal::RemoveOffscreenScene(void* scene)
{
    offscreenScenes.VectorRemoveValue(scene);
}
