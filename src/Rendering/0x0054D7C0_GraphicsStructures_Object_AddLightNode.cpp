namespace GraphicsStructures {
class ILight;
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}

namespace GraphicsStructures {
class Object {
public:
    void AddLightNode(void* lightInterface);
private:
    int pad0[0x70 / 4];
    ECBase::ECDynArray<ILight*> lightNodes;
};
}

// FUNCTION: 0x0054D7C0
void GraphicsStructures::Object::AddLightNode(void* lightInterface)
{
    if (lightNodes.VectorIndexOf((ILight**)&lightInterface) == -1)
        lightNodes.push_back((ILight**)&lightInterface);
}
