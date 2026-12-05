#include "PCH/GUIPCH.h"
#include "GUI/ScaleformManager.h"
#include "GUI/ScaleformAtlas.h"
#include "TexManager/TextureManager.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Multithreading/SynchSafePointer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "GFxRenderConfig.h"
#include "gfx/GRenderer.h"
#include "gfx/GImageInfo.h"
#include <string.h>

extern GUI::ScaleformManager *g_scaleformManager;

// out of line in the exe (0x004C3F90)
template __declspec(noinline) void ECBase::PoolString::resize(ECBase::PoolString::size_type);

// FUNCTION: 0x00516A20
GImageInfoBase *GUI::ScaleformManager::LoadImage(const char *purl)
{
    ECBase::ECString path;
    if (!strncmp(purl, "img://", 6))
        path = purl + 6;
    else if (!strncmp(purl, "imgps://", 8))
        path = purl + 8;

    int query = path.Find(L"?", 0);
    int width = 0;
    int height = 0;
    bool allowAsync = false;
    if (query > 0)
    {
        unsigned size = path.size();
        int at = path.Find(L"?Width=", query);
        if (at > 0)
            width = path.Right(size - at - 7).WideToLongSigned();
        at = path.Find(L"&Height=", query);
        if (at > 0)
            height = path.Right(size - at - 8).WideToLongSigned();
        at = path.Find(L"?Async=", query);
        allowAsync = path.Right(size - at - 7).WideToLongSigned() == 1;
        path.resize(query);
    }

    {
        AtlasInfo found = atlas.Find(path);
        if (!found.texture.empty())
        {
            Multithreading::SynchSafePointer<Graphics::Texture> sheet =
                TexManager::TextureManager::Get()->Load(found.texture, 1, 0);
            Graphics::TextureInternal *native = sheet.Get()->GetNativeTexture();
            int imageWidth = native->GetWidth();
            int imageHeight = native->GetHeight();
            imageWidth = (int)(imageWidth * found.u1 + 0.5);
            imageHeight = (int)(imageHeight * found.v1 + 0.5);
            if (width > 0)
                imageWidth = width;
            if (height > 0)
                imageHeight = height;
            GPtr<GFxRenderConfig> config = g_scaleformManager->loader.GetRenderConfig();
            GPtr<GTexture> texture = *config->GetRenderer()->CreateTexture();
            texture->SetUserData(&found);
            if (!(texture && texture->InitTextureFromFile(found.texture.ToNarrow().c_str(), imageWidth, imageHeight)))
            {
                return 0;
            }
            return new GImageInfo(texture, imageWidth, imageHeight);
        }
    }

    ECBase::ECString filePrefix(L"FILE:");
    Multithreading::SynchSafePointer<Graphics::Texture> image(0);
    if (width > 0 && height > 0 && (path.Right(3).ToLowerAscii() == L"png" || path.Right(3).ToLowerAscii() == L"jpg"))
    {
        TexManager::TextureManager::Get()->SetNextTextureSize(width, height);
    }
    if (path.find(filePrefix, 0) == 0)
    {
        path = path.CheckedSubstring(filePrefix.size(), (unsigned)-1);
        image = TexManager::TextureManager::Get()->LoadTextureFile(&path, 1);
    }
    else
    {
        ECBase::ECString name = path.Left(path.size() - 4);
        image = TexManager::TextureManager::Get()->Load(name, 1, allowAsync);
    }
    Graphics::TextureInternal *native = image.Get()->GetNativeTexture();
    int imageWidth = width > 0 ? width : native->GetWidth();
    int imageHeight = height > 0 ? height : native->GetHeight();
    GPtr<GFxRenderConfig> config = g_scaleformManager->loader.GetRenderConfig();
    GPtr<GTexture> texture = *config->GetRenderer()->CreateTexture();
    if (texture && static_cast<Renderer::GTextureD3D9Impl *>(texture.GetPtr())
                       ->InitTextureFromResource(&image, imageWidth, imageHeight))
    {
        return new GImageInfo(texture, imageWidth, imageHeight);
    }
    return 0;
}
