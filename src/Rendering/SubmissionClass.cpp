#define protected public
#include "Renderer/SubmissionClass.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IRenderableNode.h"
#include "SmartData/Attribute.h"
#undef protected

namespace std
{
template __declspec(noinline) bool vector<void *>::empty() const;
}

void _invalid_parameter_noinfo();

// From src/Rendering/0x0046F080_Renderer_SubmissionClass_SetKeepCopy.cpp
// FUNCTION: 0x0046F080
void Renderer::SubmissionClass::SetKeepCopy(bool keep)
{
    if (keep)
    {
        unk6C = unk6C | 8;
        return;
    }
    unk6C = unk6C & 0xfffffff7;
}

// From src/Rendering/0x0046F0A0_Renderer_SubmissionClass_KeepsCopy.cpp
// FUNCTION: 0x0046F0A0
bool Renderer::SubmissionClass::KeepsCopy() const
{
    bool b = (unsigned char)(unk6C >> 3) & (unsigned char)1;
    return b;
}

// From src/Rendering/0x0046F0B0_Renderer_SubmissionClass_SetForceDraw.cpp
// FUNCTION: 0x0046F0B0
void Renderer::SubmissionClass::SetForceDraw(bool force)
{
    if (force)
    {
        unk6C |= 0x20;
        return;
    }
    unk6C &= ~0x20u;
}

// From src/Rendering/0x0046F0D0_Renderer_SubmissionClass_HasIncludes.cpp
// FUNCTION: 0x0046F0D0
bool Renderer::SubmissionClass::HasIncludes()
{
    unsigned char r = (unsigned char)(unk6C >> 4) & (unsigned char)1;
    return r;
}

// From src/Rendering/0x0046F110_Renderer_SubmissionClass_SetCondition.cpp
// FUNCTION: 0x0046F110
void Renderer::SubmissionClass::SetCondition(SubmissionCondition *cond)
{
    if (condition != 0)
    {
        condition->Release(1);
    }
    condition = cond;
    cond->owner = this;
}

// From
// src/Rendering/0x0046F700_Renderer_SubmissionClass_GetFirstObjectMaterial.cpp
// FUNCTION: 0x0046F700
inline __declspec(noinline) bool Renderer::SubmissionClass::GetFirstObjectMaterial(void **out)
{
    std::vector<void *> *v = &objects;
    if (!v->empty())
    {
        void **p;
        int n = 0;
        if (v->_Myfirst == 0 || (n = ((int)v->_Mylast - (int)v->_Myfirst) >> 2) == 0)
        {
            p = (void **)&ECBase::ECDynArray<Graphics::IRenderableNode *>::s_default;
        }
        else
        {
            if (!((unsigned int)n > 0u))
            {
                _invalid_parameter_noinfo();
            }
            p = v->_Myfirst;
        }
        Graphics::IRenderableNode *o = (Graphics::IRenderableNode *)*p;
        void *m = o->GetMaterialInstance();
        if (m != 0)
        {
            void *r = ((SmartData::Attribute<void *> *)m)->Get();
            *out = r;
            return r != 0;
        }
    }
    return false;
}

extern __declspec(selectany) bool (Renderer::SubmissionClass::*const g_emit_SubmissionClass_GetFirstObjectMaterial)(
    void **) = &Renderer::SubmissionClass::GetFirstObjectMaterial;
