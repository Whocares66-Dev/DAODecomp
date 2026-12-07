#pragma once
// sizeof 0xD70 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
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
    unsigned char setUp;                                               // +0xD44 structs.csv
    char pad_0D45[0x3];                                                // +0xD45 nothing proves a field here
    int cameraRow;                                                     // +0xD48 structs.csv
    ECBase::ECString textureName;                                      // +0xD4C
    char pad_0D68[0x8];                                                // +0xD68 to the end, nothing proves a field
};
typedef char PortraitRenderer_off_targetTexture[offsetof(PortraitRenderer, targetTexture) == 0x0 ? 1 : -1];
typedef char PortraitRenderer_off_viewport[offsetof(PortraitRenderer, viewport) == 0x8 ? 1 : -1];
typedef char PortraitRenderer_off_camera[offsetof(PortraitRenderer, camera) == 0xC ? 1 : -1];
typedef char PortraitRenderer_off_lightRig[offsetof(PortraitRenderer, lightRig) == 0x10 ? 1 : -1];
typedef char PortraitRenderer_off_lightProbe[offsetof(PortraitRenderer, lightProbe) == 0x14 ? 1 : -1];
typedef char PortraitRenderer_off_scene[offsetof(PortraitRenderer, scene) == 0x18 ? 1 : -1];
typedef char PortraitRenderer_off_renderer[offsetof(PortraitRenderer, renderer) == 0x1C ? 1 : -1];
typedef char PortraitRenderer_off_creature[offsetof(PortraitRenderer, creature) == 0x20 ? 1 : -1];
typedef char PortraitRenderer_off_sourceCreature[offsetof(PortraitRenderer, sourceCreature) == 0xD40 ? 1 : -1];
typedef char PortraitRenderer_off_setUp[offsetof(PortraitRenderer, setUp) == 0xD44 ? 1 : -1];
typedef char PortraitRenderer_off_cameraRow[offsetof(PortraitRenderer, cameraRow) == 0xD48 ? 1 : -1];
typedef char PortraitRenderer_off_textureName[offsetof(PortraitRenderer, textureName) == 0xD4C ? 1 : -1];
typedef char PortraitRenderer_size[sizeof(PortraitRenderer) == 0xD70 ? 1 : -1];
