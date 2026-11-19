namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    class WindInstance;
    char pad0[0xD0];
    WindInstance** windInstances;
    unsigned int windInstanceCount;
    WindInstance* GetWindInstance(unsigned int index);
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static T s_default;
    T* data;
    unsigned int count;
    __forceinline T& At(unsigned int i) {
        if (i >= count) return s_default;
        return data[i];
    }
};
}

typedef ECBase::ECDynArray<GraphicsStructures::CSpeedTreeWind::WindInstance*> WArr;

// FUNCTION: 0x00A566C0
GraphicsStructures::CSpeedTreeWind::WindInstance* GraphicsStructures::CSpeedTreeWind::GetWindInstance(unsigned int index)
{
    return ((WArr*)&windInstances)->At(index);
}
