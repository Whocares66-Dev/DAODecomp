// Candidate for 0x00471440 Renderer::SubmissionStage::SubmitPass.
#include <xmmintrin.h>
#include "Graphics/MaterialSemantic.h"

void __cdecl _invalid_parameter_noinfo();

namespace std {
    template<class T> class vector {
    public:
        int proxy;
        T* first;
        T* last;
        T* end;
        __forceinline unsigned size() const { if (first == 0) return 0; else return last-first; }
        __forceinline T* data() { T* p=first; if (!p || (unsigned)(last-p)<=0) return 0; if (!(p<=last)) _invalid_parameter_noinfo(); if (!(p<last)) _invalid_parameter_noinfo(); return p; }
    };
}

namespace Graphics {
    class Technique {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0c();
        virtual void* vf10(int a);
    };
}

namespace SmartData {
    class Attribute {
    public:
        Graphics::MaterialSemantic* Get();
    };
}

class RenderItem {
public:
    virtual void vf00();
    virtual void vf04(void* a);
    virtual __m128* vf08();
    virtual __m128* vf0c();
    virtual void* vf10();
    virtual void vf14();
    virtual SmartData::Attribute* vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44(void* ctx, void* p, int n);
};

class RenderObject;

namespace Renderer {
    class SubmissionStage {
    public:
        int pad0[4];
        std::vector<RenderItem*> items10;
        std::vector<RenderItem*> items20;
        std::vector<RenderItem*> items30;
        int pad40[12];
        int unk70;
        RenderObject* unk74;
        int unk78;
        void SubmitPass(void* ctx);
    };
}

// FUNCTION: 0x00471440
void Renderer::SubmissionStage::SubmitPass(void* ctx)
{
    unsigned count20;
    count20 = items20.size();
    __declspec(align(8)) std::vector<RenderItem*>* v0 = &items10;
    unsigned count10 = v0->size();
    RenderItem** f20 = items20.data();
    RenderItem** f30 = items30.data();
    RenderItem** f10 = v0->data();
    SubmissionStage* self = this;

    unsigned i = 0;
    if (i < count20) {
        do {
            ((RenderItem*)f20[i])->vf04((void*)v0);
            i++;
        } while (i < (unsigned)count20);
    }

    i = 0;
    if (i < count10) {
        do {
            ((RenderItem*)f10[i])->vf40();
            i++;
        } while (i < (unsigned)count10);
    }

    i = 0;
    if (i < count10) {
        do {
            RenderItem* item = (RenderItem*)f10[i];
            SmartData::Attribute* attr = item->vf18();
            if (attr != 0) {
                Graphics::MaterialSemantic* ms = attr->Get();
                Graphics::Technique* tech = (Graphics::Technique*)ms->GetTechnique();
                void* pass = tech->vf10(self->unk78);
                *(void**)((char*)ctx + 0xe8) = f10[i];
                __m128* src = (__m128*)((RenderItem*)f10[i])->vf0c();
                *(__m128*)((char*)ctx + 0x40) = src[0];
                *(__m128*)((char*)ctx + 0x50) = src[1];
                *(__m128*)((char*)ctx + 0x60) = src[2];
                *(__m128*)((char*)ctx + 0x70) = src[3];
                src = (__m128*)((RenderItem*)f10[i])->vf08();
                *(__m128*)((char*)ctx + 0x80) = src[0];
                *(__m128*)((char*)ctx + 0x90) = src[1];
                *(__m128*)((char*)ctx + 0xa0) = src[2];
                *(__m128*)((char*)ctx + 0xb0) = src[3];
                ((RenderItem*)f10[i])->vf44(ctx, pass, self->unk78);
            }
            i++;
        } while (i < (unsigned)count10);
    }

    unsigned count30 = self->items30.size();

    i = 0;
    if (i < (unsigned)count30) {
        do {
            ((RenderItem*)f30[i])->vf04((void*)v0);
            i++;
        } while (i < (unsigned)count30);
    }
}

