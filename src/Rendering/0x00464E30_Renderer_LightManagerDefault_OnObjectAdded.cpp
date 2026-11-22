extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Graphics/ISceneSubManager.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
namespace std {
template<class T> class vector {
public:
    void* unk0; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { if (!first) return 0; return last - first; }
    __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (i < size()) return checked(i); return s_default; }
};
}
namespace Renderer {
class LightList { public: char pad[0x18]; void Insert(GraphicsStructures::ObjectNodePointLight*); };
class LightManagerDefault : public Graphics::ISceneSubManager {
public:
    virtual void OnObjectAdded(void*);
    virtual void OnObjectRemoved(void*);
    virtual void OnObjectEvent(void*, int);
    void MarkChanged();
    LightList levelDynamic, levelStatic, probes, ambient, figureStatic, figureDynamic;
    static int pointLights, pointLightsOther, lightsOfType2, lightsOfType3;
};
}
typedef std::vector<GraphicsStructures::ILight*> LightVector;
typedef LightVector* (__thiscall *GetLightsFn)(void*);
typedef int (__thiscall *LightFn)(GraphicsStructures::ILight*);
__forceinline int LightType(GraphicsStructures::ILight* p) { return ((LightFn*)(*(void***)p))[4](p); }
__forceinline int LightDomain(GraphicsStructures::ILight* p) { return ((LightFn*)(*(void***)p))[5](p); }
// FUNCTION: 0x00464E30
void Renderer::LightManagerDefault::OnObjectAdded(void* object)
{
    char* base = object ? (char*)object - 8 : 0;
    void* iface = base + 8;
    LightVector* lights = ((GetLightsFn*)(*(void***)iface))[0x2d](iface);
    unsigned count = lights->size();
    unsigned i = 0;
    int added = 0;
    while (i < count) {
        if (LightDomain((*lights)[i]) == 1) {
            if (LightType((*lights)[i]) == 1) {
                if (static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i])->IsStatic())
                    figureStatic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i]));
                else
                    figureDynamic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i]));
            }
        } else if (LightType((*lights)[i]) == 1) {
            if (static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i])->IsStatic()) {
                levelStatic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i]));
                ++pointLightsOther;
                ++added;
            } else {
                levelDynamic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i]));
                ++pointLights;
            }
        } else if (LightType((*lights)[i]) == 2) {
            ambient.Insert(static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i]));
            ++lightsOfType2;
            ++added;
        } else if (LightType((*lights)[i]) == 3) {
            probes.Insert(static_cast<GraphicsStructures::ObjectNodePointLight*>((*lights)[i]));
            ++lightsOfType3;
            ++added;
        }
        ++i;
    }
    if (added != 0) MarkChanged();
}
