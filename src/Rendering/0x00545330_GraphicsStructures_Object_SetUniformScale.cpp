// Candidate for 0x00545330 GraphicsStructures::Object::SetUniformScale.
#include <xmmintrin.h>
#include "Math/Vector4f.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/ISceneInstance.h"

// FUNCTION: 0x00545330
void GraphicsStructures::Object::SetUniformScale(float scale)
{
    if (this->scale != scale) {
        this->scale = scale;
        // ObjectBlueprint (no header yet): bounds min +0xE0, max +0xF0
        Math::Vector4f* __restrict p = (Math::Vector4f*)((char*)blueprint.Get() + 0xf0);
        __declspec(align(16)) Math::Vector4f v, t;
        v.x = p->x; v.y = p->y; v.z = p->z; v.w = p->w;
        t.x = v.x; t.y = v.y; t.z = v.z; t.w = v.w;
        v.x = scale; v.y = scale; v.z = scale; v.w = 1.0f;
        *(__m128*)&t = _mm_mul_ps(*(__m128*)&t, *(__m128*)&v);
        v.x = t.x; v.y = t.y; v.z = t.z; v.w = t.w;
        v.NormalizeW();
        *(__m128*)&boundsMax = *(__m128*)&v;
        p = (Math::Vector4f*)((char*)blueprint.Get() + 0xe0);
        v.x = p->x; v.y = p->y; v.z = p->z; v.w = p->w;
        t.x = v.x; t.y = v.y; t.z = v.z; t.w = v.w;
        v.x = scale; v.y = scale; v.z = scale; v.w = 1.0f;
        *(__m128*)&t = _mm_mul_ps(*(__m128*)&t, *(__m128*)&v);
        v.x = t.x; v.y = t.y; v.z = t.z; v.w = t.w;
        v.NormalizeW();
        _mm_store_ps((float*)&boundsMin, *(__m128*)&v);

        if (boundsBox != 0) {
            Graphics::ISceneInstance* scene = boundsBox->GetScene();
            boundsBox->DetachFromNode(rootNode);
            Graphics::IBaseObject* ib = (Graphics::IBaseObject*)boundsBox;
            scene->RemoveObject(ib, false);
            if (boundsBox != 0) {
                delete boundsBox;
            }
            Object* __restrict self = this;
            boundsBox = 0;
            self->ShowBoundsBox(true, scene);
        }
        placeChanged = true;
        transformsPending = true;
    }
}

