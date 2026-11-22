#include "GraphicsStructures/SceneCamera.h"
// Isolate the legacy header's opaque wstring from the verified string type.
#define wstring ECStringWideString
#include "ECBase/ECString.h"
#undef wstring
namespace std { template<class T> class list { public: int pad[4]; void push_back(const T&); }; }
namespace Eclipse {
class IGraphicsInternal {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
 virtual void vf30(); virtual Graphics::ISceneInstance* CreateScene(); virtual void vf38();
 virtual int GetFrequency(); virtual int GetDword_0x50();
}; }
extern Eclipse::IGraphicsInternal* g_graphics;
extern float g_cameraFarClipDistance;
void* operator new(unsigned int);
void operator delete(void*);
class EclipseGame {
public:
 char pad0[0x3c];
 std::list<void*> scenes;
 Graphics::ISceneInstance* mainScene;
 Graphics::ISceneInstance* guiScene;
 Graphics::ISceneInstance* CreateScene(bool createGuiScene, bool arg2);
};
class SceneCameraName : public std::wstring { public: __forceinline SceneCameraName(const wchar_t* s) : std::wstring(s) {} };
__forceinline void SetCameraViewport(Graphics::ICamera* camera, Eclipse::IGraphicsInternal* graphics) { camera->SetViewport(0, 0, graphics->GetDword_0x50(), graphics->GetFrequency()); }
// FUNCTION: 0x0040AE60
Graphics::ISceneInstance* EclipseGame::CreateScene(bool createGuiScene, bool arg2)
{
 Graphics::ISceneInstance* scene = g_graphics->CreateScene();
 void* sceneValue = scene;
 if (createGuiScene || !mainScene) {
  Graphics::ICamera* camera = new GraphicsStructures::SceneCamera(&SceneCameraName(L"SceneCamera"), true, 0);
  scene->SetCamera(camera, true, true);
  if (arg2) camera->CreateGuiScene();
  else camera->SetScene(guiScene);
  camera->SetFieldOfView(1.25f);
  camera->SetNearFar(0.15000000596046448f, g_cameraFarClipDistance);
  SetCameraViewport(camera, g_graphics);
 } else {
  scene->SetCamera(mainScene->GetDword_0xC0(), false, true);
 }
 scenes.push_back(sceneValue);
 return scene;
}


