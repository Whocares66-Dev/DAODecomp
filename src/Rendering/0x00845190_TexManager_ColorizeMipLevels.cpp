#include <windows.h>
#include <math.h>
#include "Graphics/Texture.h"
#include "Graphics/Texture2D.h"
#include "Graphics/LockedRect.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/SynchSafePointer.h"

__declspec(noinline) Graphics::TextureInternal* Graphics::Texture::GetNativeTexture()
{
    return reinterpret_cast<Graphics::TextureInternal*>(nativeTexture);
}

__declspec(noinline) unsigned int Graphics::TextureInternal::GetLevels()
{
    return levels;
}

namespace TexManager {
    void __stdcall ColorizeMipLevels(Multithreading::SynchSafePointer<Graphics::Texture>* texture);
}

static __forceinline Graphics::TextureInternal* GetInternal(Multithreading::SynchSafePointer<Graphics::Texture>* t)
{
    return t->Get()->GetNativeTexture();
}

static __forceinline void Product(int a, int b, int& out, int& height)
{
    out = (int)((__int64)a * b);
    height = a;
}

struct DimensionsResult { int w, h; };
static __forceinline DimensionsResult Dimensions(Multithreading::SynchSafePointer<Graphics::Texture>* texture)
{
    DimensionsResult r;
    r.w = GetInternal(texture)->GetWidth();
    r.h = GetInternal(texture)->GetHeight();
    if (r.w == -1) {
        r.w = GetInternal(texture)->GetEdgeLength();
        r.h = r.w;
    }
    return r;
}

// FUNCTION: 0x00845190
void __stdcall TexManager::ColorizeMipLevels(Multithreading::SynchSafePointer<Graphics::Texture>* __restrict texture)
{
    Graphics::Texture2D* tex;
    DimensionsResult dims = Dimensions(texture);
    int w = dims.w, h = dims.h;
    int levels = (int)GetInternal(texture)->GetLevels();
    Math::Float4 c[2];
    c[0].x = 0.0f;
    int count, mipH;
    Product(h, w, count, mipH);
    c[0].y = 255.0f; c[0].z = 0.0f; c[0].w = 255.0f;
    c[1].x = 255.0f; c[1].y = 0.0f; c[1].z = 0.0f; c[1].w = 255.0f;
    Graphics::GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    tex = dev->CreateTexture2D(w, h, levels, 0, 3, 1);
    texture->Get()->ReleaseNative();
    if (levels == 0) {
        levels = 1;
    }
    for (int i = 0; i < levels; ++i) {
        Graphics::LockedRect lr;
        RECT r; r.bottom = mipH; r.top = 0; r.left = 0; r.right = w;
        tex->LockLevel(i, reinterpret_cast<int*>(&r), &lr, 0);
        unsigned int* bits = (unsigned int*)lr.bits;
        float t;
        if (i == 0) {
            t = 0.0f;
        } else {
            t = (float)i / (levels - 1);
            t = sqrtf(t);
            t = sqrtf(t);
        }
        Math::Float4 a;
        Math::Float4 b;
        Math::Float4 sum;
        reinterpret_cast<Math::VectorUA4f*>(
            Math::Vector4f::Scaled_cdecl(reinterpret_cast<Math::Vector4f*>(&b), t, reinterpret_cast<const Math::Vector4f*>(&c[1]))
        )->Add(&sum, Math::Vector4f::Scaled_cdecl(reinterpret_cast<Math::Vector4f*>(&a), 1.0f - t, reinterpret_cast<const Math::Vector4f*>(&c[0])));
        unsigned int color = dev->PackColor(&sum.x);
        for (int k = 0; k < count; ++k) {
            bits[k] = color;
        }
        tex->UnlockLevel(i);
        w = (w + 1) >> 1;
        mipH = (mipH + 1) >> 1;
        count = w * mipH;
    }
    texture->Get()->SetNativeTexture(tex);
}
