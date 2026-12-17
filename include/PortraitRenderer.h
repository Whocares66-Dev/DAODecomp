#pragma once
// sizeof 0xD70; 0 virtual slots of its own, 0 overrides.
#include "CCCreature.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>
class CAppearance;
namespace Graphics
{
class IBaseObject;
class ISceneInstance;
class IViewport;
class Texture;
} // namespace Graphics
namespace GraphicsStructures
{
class SceneCamera;
}
namespace Renderer
{
class Renderer;
}

class PortraitRenderer
{
  public:
    PortraitRenderer(CCCreature *owner); // 0x007F3D80
    static const wchar_t *s_namePrefix;  // 0x00C11C48
    void PlaceCamera(float, float, float, float, float, float, float,
                     float);                    // 0x007F3130
    void ReadPortraitRow();                     // 0x007F3740
    void RefreshClone(CAppearance *appearance); // 0x007F4440
    void Release();                             // 0x007F3950
    unsigned char Render(char refreshClone, char placeCamera,
                         char usePresetPortrait); // 0x007F46E0
    void SavePortraitImage(const wchar_t *name);  // 0x007F3AB0
    void Setup();                                 // 0x007F3E20
    void UpdateGraphicsObject();                  // 0x007F3120
    ~PortraitRenderer();                          // 0x007F3D00

    Multithreading::SynchSafePointer<Graphics::Texture> targetTexture; // +0x0
    Graphics::IViewport *viewport;                                     // +0x8
    GraphicsStructures::SceneCamera *camera;                           // +0xC
    Graphics::IBaseObject *lightRig;                                   // +0x10
    Graphics::IBaseObject *lightProbe;                                 // +0x14
    Graphics::ISceneInstance *scene;                                   // +0x18
    Renderer::Renderer *renderer;                                      // +0x1C
    CCCreature creature;                                               // +0x20 (0xD20 bytes)
    CCCreature *sourceCreature;                                        // +0xD40
    unsigned char setUp;                                               // +0xD44
    char pad_0D45[0x3];                                                // +0xD45 nothing proves a field here
    int cameraRow;                                                     // +0xD48
    ECBase::ECString textureName;                                      // +0xD4C
    char pad_0D68[0x8];                                                // +0xD68 to the end, nothing proves a field
};
