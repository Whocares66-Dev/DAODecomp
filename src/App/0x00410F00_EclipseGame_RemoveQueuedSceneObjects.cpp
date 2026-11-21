extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures { class Object { public: virtual ~Object(); }; }
namespace Graphics { class ISceneInstance { public: void RemoveObject(GraphicsStructures::Object*, bool); }; }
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
namespace ECBase {
template<class T> class ECDynArray {
public:
 int unk0; T* first; T* last; T* end;
 static T s_default;
 void Clear(bool freeMemory);
 __forceinline int Count() const { if (!first) return 0; return last-first; }
 __forceinline T& ElementAt(unsigned i) {
   if (!(i < (unsigned)Count())) _invalid_parameter_noinfo();
   return first[i];
 }
 __forceinline T& operator[](unsigned i) {
   if (i < (unsigned)Count()) return ElementAt(i);
   return s_default;
 }
};
template<class T> T ECDynArray<T>::s_default;
}
class EclipseGame {
public:
 char pad0[0x1f8];
 ECBase::ECDynArray<GraphicsStructures::Object*> vec1F8;
 void RemoveQueuedSceneObjects();
};
// FUNCTION: 0x00410F00
void EclipseGame::RemoveQueuedSceneObjects() {
 int count = vec1F8.Count();
 for (int i=0; i<count; ++i) {
  GraphicsStructures::Object*& slot = vec1F8[i];
  Eclipse::IGraphicsInternal* graphics = g_graphics;
  GraphicsStructures::Object* obj = slot;
  graphics->GetCurrentScene()->RemoveObject(obj, false);
  delete obj;
 }
 vec1F8.Clear(false);
}




