#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIMap (sizeof 0xE8: DragonAgeGUISystem::DragonAgeGUISystem 0x00613B40
// pushes 0xE8 before operator new, constructor 0x0072FA10). Derived from
// GUI::GUIScene (0xC0).
#include "GUI/GUIScene.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>
namespace Graphics
{
class Texture;
class RenderStream;
class Batch;
class MaterialObjectInstance;
class IViewport;
} // namespace Graphics
namespace Renderer
{
class RenderContext;
}

namespace GUI
{
class GUIMap : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072F380
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072F9A0
    virtual void RegisterClass();                // override slot 2, 0x0072F3B0
    virtual ~GUIMap();                           // override slot 4, 0x0072F2D0
    virtual void OnShow();                       // override slot 5, 0x0072F410
    virtual void Close();                        // override slot 6

    GUIMap();                         // 0x0072FA10
    GUIMap(const GUIMap &other);      // 0x0072F4F0
    void SetBrushScale(float scale);  // 0x0072F030
    void StampBrush(float *brush);    // 0x0072F040
    void BeginMaskRender(bool clear); // 0x0072F110
    void EndMaskRender();             // 0x0072F1B0
    void ReleaseMaskResources();      // 0x0072F220
    void CreateMaskResources();       // 0x0072F5D0
    static const wchar_t *s_maskName;

    bool maskActive; // +0xC0
    char padC1[3];
    float brushScale; // +0xC4
    // +0xC8 the 256x256 "mapmask" render target
    // (TextureManager::CreateRenderTarget in CreateMaskResources 0x0072F5D0)
    Multithreading::SynchSafePointer<Graphics::Texture> holder; // +0xC8
    Graphics::RenderStream *brushVertexStream;                  // +0xD0 vertex stream (GraphicsDriver slot
                                                                // 0x5C DestroyStream in ReleaseMaskResources)
    Graphics::Batch *brushBatch;                                // +0xD4 batch (slot 0x6C DestroyBatch)
    Graphics::MaterialObjectInstance *visibilityBrushMaterial;  // +0xD8 "mapvisbrush" instance
    Graphics::MaterialObjectInstance *fogBrushMaterial;         // +0xDC "mapfogbrush" instance
    Graphics::IViewport *maskViewport;                          // +0xE0 viewport (slot 0x40 DestroyViewport)
    Renderer::RenderContext *brushRenderContext;                // +0xE4 (operator new 0x150)
};
} // namespace GUI
typedef char GUI__GUIMap_off_maskActive[offsetof(GUI::GUIMap, maskActive) == 0xC0 ? 1 : -1];
typedef char GUI__GUIMap_off_brushScale[offsetof(GUI::GUIMap, brushScale) == 0xC4 ? 1 : -1];
typedef char GUI__GUIMap_off_holder[offsetof(GUI::GUIMap, holder) == 0xC8 ? 1 : -1];
typedef char GUI__GUIMap_size[sizeof(GUI::GUIMap) == 0xE8 ? 1 : -1];
