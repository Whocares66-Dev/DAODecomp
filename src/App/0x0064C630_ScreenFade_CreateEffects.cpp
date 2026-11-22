// Resource kinds are read into locals inside the null checks to preserve immediate comparisons.
#include "Renderer/FBFloat32Resource.h"
// FrameBufferEffects.h conflicts with the FrameBufferResource definition above; its needed declarations follow.


void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T>
class vector {
public:
    int unk;
    T* first;
    T* last;
    T* end;
    static T s_default;

    explicit vector(unsigned int n);
    bool empty() const;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline T& front() {
        T* p;
        unsigned int n;
        if (first == 0 || (n = (unsigned int)(last - first)) == 0) {
            p = &s_default;
        } else {
            if (!(0 < n)) {
                _invalid_parameter_noinfo();
            }
            p = first;
        }
        return *p;
    }
};
}

#include "Math/VectorUA4f.h"

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void RemoveAt(unsigned int index);
    void DeleteAll(bool deleteElements);
};
}

namespace Renderer {
class FBVector4fResource : public FrameBufferResource {
public:
    Math::VectorUA4f value;
};
class FBEclipseResource : public FrameBufferResource {
public:
    int engineValue;
    float value;
    int pad34[2];
    unsigned char held;
};

class FrameBufferEffect {
public:
    FrameBufferResource* FindResource(const std::wstring& name);
    void SetEnabled(bool enabled);
};

class FrameBufferEffects {
public:
    void Add(void* effect, unsigned char sort);
};

int __cdecl LoadFrameBufferEffects(const std::wstring* fileName, void* effectsOut);
}

extern Renderer::FrameBufferEffects g_screenFrameBufferEffects;

class ScreenFade {
public:
    Renderer::FrameBufferEffect* blurEffect;
    Renderer::FrameBufferResource* blurTime;
    Renderer::FrameBufferResource* blurFadeOutStart;
    Renderer::FrameBufferResource* blurDirection;
    int blurState;
    Renderer::FrameBufferEffect* colorFadeEffect;
    Renderer::FrameBufferResource* colorFadeTime;
    float colorFadeValue;

    void CreateEffects();
};

// FUNCTION: 0x0064C630
void ScreenFade::CreateEffects()
{
    if (colorFadeEffect == 0) {
        std::vector<Renderer::FrameBufferEffect*> effects(0);
        {
            std::wstring name(L"da_colorfade");
            Renderer::LoadFrameBufferEffects(&name, &effects);
        }
        if (!effects.empty()) {
            colorFadeEffect = effects.front();
            ((ECBase::ECDynArray<unsigned int>*)&effects)->RemoveAt(0);
        }
        ((ECBase::ECDynArray<void*>*)&effects)->DeleteAll(false);
        if (colorFadeEffect == 0) {
            return;
        }
        {
            std::wstring name(L"Time");
            colorFadeTime = colorFadeEffect->FindResource(name);
        }
        colorFadeValue = 0.0f;
        Math::VectorUA4f startColour(0.0f, 0.0f, 0.0f, 0.0f);
        Math::VectorUA4f endColour(0.0f, 0.0f, 0.0f, 1.0f);
        Renderer::FrameBufferResource* p;
        {
            std::wstring name(L"StartColour");
            p = colorFadeEffect->FindResource(name);
        }
        if (p != 0) {
            int resourceKind = p->kind;
            if (resourceKind == 4)
                ((Renderer::FBVector4fResource*)p)->value.Math::VectorUA4f::VectorUA4f(&startColour);
        }
        {
            std::wstring name(L"EndColour");
            p = colorFadeEffect->FindResource(name);
        }
        if (p != 0) {
            int resourceKind = p->kind;
            if (resourceKind == 4)
                ((Renderer::FBVector4fResource*)p)->value.Math::VectorUA4f::VectorUA4f(&endColour);
        }
        Renderer::FrameBufferResource* f;
        {
            std::wstring name(L"TimeToFade");
            f = colorFadeEffect->FindResource(name);
        }
        if (f != 0) {
            int resourceKind = f->kind;
            if (resourceKind == 3)
                ((Renderer::FBFloat32Resource*)f)->SetValue(1.0f);
        }
        if (colorFadeTime != 0) {
            int resourceKind = colorFadeTime->kind;
            if (resourceKind == 5)
                ((Renderer::FBEclipseResource*)colorFadeTime)->held = 1;
        }
        colorFadeEffect->SetEnabled(true);
    }
    if (blurEffect == 0) {
        std::vector<Renderer::FrameBufferEffect*> blurEffects(0);
        {
            std::wstring name(L"da_blurdesaturate");
            Renderer::LoadFrameBufferEffects(&name, &blurEffects);
        }
        if (!blurEffects.empty()) {
            blurEffect = blurEffects.front();
            ((ECBase::ECDynArray<unsigned int>*)&blurEffects)->RemoveAt(0);
        }
        ((ECBase::ECDynArray<void*>*)&blurEffects)->DeleteAll(false);
        if (blurEffect != 0) {
            {
                std::wstring name(L"Time");
                blurTime = blurEffect->FindResource(name);
            }
            {
                std::wstring name(L"FadeOutStart");
                blurFadeOutStart = blurEffect->FindResource(name);
            }
            {
                std::wstring name2(L"FadeDirection");
                blurDirection = blurEffect->FindResource(name2);
            }
            blurEffect->SetEnabled(false);
            g_screenFrameBufferEffects.Add(blurEffect, 1);
        }
    }
}


