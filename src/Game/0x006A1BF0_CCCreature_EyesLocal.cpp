// Candidate for 0x006A1BF0 CCCreature::EyesLocal.
#include "AnimBase.h"
#include "CCCreature.h"
#include "ECBase/ECString.h"

#include <xmmintrin.h>
#include <string.h>
#include <math.h>
#include <dao_x87.h>
#include "Math/Matrix4x4f.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "GraphicsStructures/ObjectNode.h"


extern float g_defaultCreatureHeight;


// Each bone name is the caller's temporary (no /GS buffer cookie).
static __forceinline GraphicsStructures::ObjectNode* FindBoneNamed(Graphics::IAnimatable* skeleton, const ECBase::ECString& name)
{
    return skeleton->FindNodeByName(&name);
}

// FUNCTION: 0x006A1BF0
void CCCreature::EyesLocal(float* out)
{
    __declspec(align(16)) float m[16];
    __declspec(align(16)) float e[16];
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject* model = anim->modelLods->currentModel;
        if (model != 0 && model->AsAnimatable() != 0)
        {
            GraphicsStructures::ObjectNode* left;
            GraphicsStructures::ObjectNode* right;
            left = FindBoneNamed(model->AsAnimatable(), L"eye_Left");
            right = FindBoneNamed(model->AsAnimatable(), L"eye_Right");
            if (left == 0 || right == 0)
            {
                left = FindBoneNamed(model->AsAnimatable(), L"LeftEye");
                right = FindBoneNamed(model->AsAnimatable(), L"RightEye");
            }
            if (left != 0 && right != 0)
            {
                __declspec(align(16)) float v1[4];
                __declspec(align(16)) float v2[4];
                left->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v1, m, (float*)Math::Vector4f::UnitW());
                right->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v2, m, (float*)Math::Vector4f::UnitW());
                out[0] = (v1[0] + v2[0]) * 0.5f;
                out[1] = (v1[1] + v2[1]) * 0.5f;
                out[2] = (v1[2] + v2[2]) * 0.5f;
                return;
            }
            GraphicsStructures::ObjectNode* head;
            head = FindBoneNamed(model->AsAnimatable(), L"Head");
            if (head != 0)
            {
                __declspec(align(16)) float v[4];
                head->GetBindMatrices(m, e);
                Math::Matrix4x4f::MultiplyVector4(v, m, (float*)Math::Vector4f::UnitW());
                out[0] = v[0];
                out[1] = v[1];
                out[2] = v[2];
                return;
            }
        }
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = g_defaultCreatureHeight;
}


