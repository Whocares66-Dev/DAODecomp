// Candidate for 0x004709B0 Renderer::SubmissionStage::SubmitDefault.

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int pad; T* first; T* last; T* end;
    __forceinline unsigned size() const { if (first == 0) return 0; else return last - first; }
    __forceinline T* data() { T* p = first; if (!p || (unsigned)(last-p) <= 0) return 0; if (p > last) _invalid_parameter_noinfo(); if (p >= last) _invalid_parameter_noinfo(); return p; }
};
}
#include <xmmintrin.h>

struct Matrix4x4 {
    __m128 r0;
    __m128 r1;
    __m128 r2;
    __m128 r3;
};

struct RenderContext;

class RenderItem {
public:
    virtual void vf00();
    virtual void vf04(void* list);
    virtual const Matrix4x4& vf08();
    virtual const Matrix4x4& vf0C();
    virtual void vf10();
    virtual void vf14(RenderContext* ctx);
};
class AffinityDirective {
public:
    virtual void vf00();
    virtual void vf04(void* list);
    virtual void vf08(RenderItem* node);
};

struct RenderContext {
    char pad0[0x40];
    Matrix4x4 mat40;
    Matrix4x4 mat80;
    char padC0[0x28];
    RenderItem* unkE8;
};

namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[0x10];
        std::vector<RenderItem*> items10;
        std::vector<AffinityDirective*> items20;
        std::vector<AffinityDirective*> items30;
        std::vector<AffinityDirective*> items40;
        void SubmitDefault(RenderContext* ctx);
    };
}

// FUNCTION: 0x004709B0
void Renderer::SubmissionStage::SubmitDefault(RenderContext* ctx)
{
    unsigned int n20 = items20.size();
    unsigned int n40 = items40.size();
    unsigned int n10 = items10.size();

    AffinityDirective** p20 = items20.data();
    AffinityDirective** p40 = items40.data();
    AffinityDirective** p30 = items30.data();
    RenderItem** p10 = items10.data();

    for (unsigned int i = 0; i < n20; ++i) {
        p20[i]->vf04(&items10);
    }

    for (unsigned int i = 0; i < n10; ++i) {
        RenderItem* node = p10[i];
        for (unsigned int j = 0; j < n40; ++j) {
            p40[j]->vf08(node);
        }
        ctx->unkE8 = node;
        const Matrix4x4& m40 = node->vf0C();
        ctx->mat40.r0 = m40.r0;
        ctx->mat40.r1 = m40.r1;
        ctx->mat40.r2 = m40.r2;
        ctx->mat40.r3 = m40.r3;
        const Matrix4x4& m80 = node->vf08();
        ctx->mat80.r0 = m80.r0;
        ctx->mat80.r1 = m80.r1;
        ctx->mat80.r2 = m80.r2;
        ctx->mat80.r3 = m80.r3;
        node->vf14(ctx);
    }

    unsigned int n30 = items30.size();
    for (unsigned int i = 0; i < n30; ++i) {
        p30[i]->vf04(&items10);
    }
}
