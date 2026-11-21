#include <vector>
namespace GraphicsStructures { class Object; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int index) {
        if (index < size()) return std::vector<T>::operator[](index);
        return s_default;
    }
};
}
class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual bool IsLoaded() = 0;
    virtual void EnsureFrameBufferEffects();
    virtual bool LoadRml(void*, void*) = 0;
    virtual GraphicsStructures::Object* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    int pad0[(0x2A8-4)/4];
    ECBase::ECDynArray<GraphicsStructures::Object*> sceneObjects;
};
// FUNCTION: 0x00A28880
GraphicsStructures::Object* IRoomLayout::GetSceneObject(unsigned int index)
{
    GraphicsStructures::Object* result = 0;
    if (index < GetSceneObjectCount()) result = sceneObjects[index];
    return result;
}
