#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
namespace Eclipse {
class IGraphicsInternal {
public:
 virtual void EnableGameRendering(); virtual void StartRenderer(); virtual void ChangeDisplayMode();
 virtual void StopRenderer(); virtual void DestroyRegisteredObjects(); virtual void ApplyLightQuality();
 virtual void AddFrameBufferEffect(); virtual void RemoveFrameBufferEffect(); virtual void SetCurrentScene();
 virtual Graphics::ISceneInstance* GetCurrentScene();
};
}
extern Eclipse::IGraphicsInternal* g_graphics;
template<class T> T ECBase::ECDynArray<T>::s_default;
class EclipseGame {
public:
 char pad0[0x1f8];
 ECBase::ECDynArray<GraphicsStructures::Object*> vec1F8;
 void RemoveQueuedSceneObjects();
};
// FUNCTION: 0x00410F00
void EclipseGame::RemoveQueuedSceneObjects() {
 int count = vec1F8.size();
 for (int i=0; i<count; ++i) {
  GraphicsStructures::Object*& slot = vec1F8.At(i);
  Eclipse::IGraphicsInternal* graphics = g_graphics;
  GraphicsStructures::Object* obj = slot;
  graphics->GetCurrentScene()->RemoveObject(obj, false);
  delete obj;
 }
 vec1F8.DeleteAll(false);
}





