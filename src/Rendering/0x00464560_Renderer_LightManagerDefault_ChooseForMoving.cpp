#include <xmmintrin.h>
#include <math.h>
#include "Graphics/ISceneSubManager.h"
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
// Slot 0x08 takes an output vector; its parameters are omitted in the shared header.
#define vf08() GetPosition(float* out)
// Keep the older header's fuller vector declaration separate from the verified one.
#define vector ObjectNodeVector
#include "GraphicsStructures/ObjectNodeLight.h"
#undef vector
#undef vf08
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; Vector4f& operator=(const Vector4f&); }; }
struct __declspec(align(16)) Vector3 { float x,y,z; static __forceinline float* UnitX(); static Vector3* Normalized(Vector3*, const Vector3*); };


namespace General { template<class T> class SafePointer { public: T* target; int unk4; T* Get(); }; }
namespace Renderer { class LightState; }
namespace Graphics { class IBaseObject;
class IRenderableNode { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual IBaseObject* GetOwnerObject(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual void vf60(); virtual void vf64(); virtual Renderer::LightState* GetLightState(); virtual int GetRoomId();
};
}
namespace Renderer {
class LightGroup {};
class LightState { public: int pad[4]; LightGroup staticGroup; int pad1[3]; LightGroup probeGroup; int pad2[3]; LightGroup ambientGroup; int pad3[119]; int lightsStamp,layoutStamp,frameStamp; void SetSun(float*,float*); };
class LightList { public: int pad0[2]; std::ObjectNodeVector<General::SafePointer<ObjectNodeLightReference> > references; void ChooseFor(void*,float,void*,bool,int,int,int,unsigned,void*); int AdvanceGroupFades(LightGroup*,bool); };
template<class T> T* __fastcall VectorAtOrEmpty(void*, float*, unsigned);
class LightManagerDefault : public Graphics::ISceneSubManager { public: LightList levelDynamic,levelStatic,probes,ambient,figureStatic,figureDynamic; int pad0[13]; int lightsStamp,layoutStamp,frameStamp;
 void* LightSubsetOf(void*); void SetSunOf(void*,void*,float*,float*,bool); void BoundsOf(void*,void*,void*,float*,float*); void ChooseForMoving(Graphics::IRenderableNode**,Math::Vector4f*,Math::Vector4f*,bool);
};
}

__forceinline float* Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}

Vector3* Vector3::Normalized(Vector3* __restrict out, const Vector3* v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f) {
        float* u = Vector3::UnitX();
        out->x = u[0];
        out->y = u[1];
        out->z = u[2];
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

__forceinline Math::Vector4f SunDirection(float x,float y,float z) { Math::Vector4f v; v.x=x; v.y=y; v.z=z; v.w=1.0f; return v; }
extern int g_graphicsDetailLevel;
// FUNCTION: 0x00464560
void Renderer::LightManagerDefault::ChooseForMoving(Graphics::IRenderableNode** pr,Math::Vector4f* p2,Math::Vector4f* p3,bool p4)
{

    GraphicsStructures::ObjectNode* node = *pr ? (GraphicsStructures::ObjectNode*)((char*)*pr - 0x180) : 0;
    Graphics::IRenderableNode* renderable = (Graphics::IRenderableNode*)(node + 1);
    LightState* state = renderable->GetLightState();
    if (!state || state->frameStamp == frameStamp) return;
    state->frameStamp = frameStamp;
    bool changed = state->layoutStamp != layoutStamp;
    int flags = renderable->GetRoomId();
    void* subset = LightSubsetOf(renderable);
    SetSunOf(state,subset,&p2->x,&p3->x,changed);
    void* owner = renderable->GetOwnerObject();
    *(float*)&p2 = 0.0f;
    Math::Vector4f centre;
    centre.x=0.0f; centre.y=0.0f; centre.z=0.0f;
    BoundsOf(owner,renderable,state,&centre.x,(float*)&p2);
    bool atOnce;
    if (changed || state->lightsStamp != lightsStamp) atOnce = true;
    else atOnce = false;
    figureDynamic.ChooseFor(&centre,*(float*)&p2,state,changed,1,flags,-1,0xff,0);
    figureStatic.ChooseFor(&centre,*(float*)&p2,&state->staticGroup,changed,0,flags,-1,0xff,subset);
    probes.ChooseFor(&centre,*(float*)&p2,&state->probeGroup,changed,0,flags,-1,0xff,0);
    if (p4) {
        if (atOnce) ambient.ChooseFor(&centre,*(float*)&p2,&state->ambientGroup,changed,0,flags,-1,0xff,0);
        else ambient.AdvanceGroupFades(&state->ambientGroup,changed);
    }
    if (g_graphicsDetailLevel == 0 && figureStatic.references.size()>1 && p3->x==0.0f && p3->y==0.0f && p3->z==0.0f) {
        General::SafePointer<ObjectNodeLightReference>* handle = VectorAtOrEmpty<General::SafePointer<ObjectNodeLightReference> >(&figureStatic.references,&p3->x,1);
        GraphicsStructures::ObjectNodeLight* light = (GraphicsStructures::ObjectNodeLight*)handle->Get()->unk18;
        Math::Vector4f position; position.x=0.0f; position.y=0.0f; position.z=0.0f;
        ((GraphicsStructures::ILight*)((char*)light+0x180))->GetPosition(&position.x);
        Math::Vector4f color; color.x=0.0f; color.y=0.0f; color.z=0.0f; color.w=0.0f; light->Color(&color.x);
        Math::Vector4f sun; sun.x=0.0f; sun.y=0.0f; sun.z=0.0f; sun.w=1.0f;
        Math::Vector4f direction;
        if (fabs(centre.x-position.x)>0.001f || fabs(centre.y-position.y)>0.001f || fabs(centre.z-position.z)>0.001f) {
            *(__m128*)&direction = _mm_sub_ps(*(__m128*)&centre,*(__m128*)&position);
            Vector3 result; Vector3* normalized = Vector3::Normalized(&result,(Vector3*)&direction);
            sun = SunDirection(normalized->x,normalized->y,normalized->z);
        } else { sun = SunDirection(0.0f,1.0f,0.0f); }
         state->SetSun(&sun.x,&color.x);
    }
    state->lightsStamp=lightsStamp; state->layoutStamp=layoutStamp;
}



