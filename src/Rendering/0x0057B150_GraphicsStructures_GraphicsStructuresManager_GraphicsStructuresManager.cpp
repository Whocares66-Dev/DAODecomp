#include "Multithreading/Mutex.h"    // verified class header (tools/adopt.py)
#include "Renderer/LightStatePool.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#undef GetObject

namespace ECBase {
template <> ECDynArray<int>::ECDynArray(unsigned int);
template <> ECDynArray<unsigned int>::ECDynArray(unsigned int);
} // namespace ECBase
namespace std {
template <> void vector<int>::_Tidy() throw();
template <> void vector<unsigned int>::_Tidy() throw();
} // namespace std

namespace GraphicsStructures {
class DependencyList {
public:
  DependencyList();
  ~DependencyList();
  bool Load(const ECBase::ECString &name);
  int pad[0x44 / 4];
};
} // namespace GraphicsStructures

namespace Graphics {
class IGraphicsStructuresManager {
public:
  ~IGraphicsStructuresManager();
};
} // namespace Graphics

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
  GraphicsStructuresManager();
  virtual ~GraphicsStructuresManager();
  virtual void GetMemoryFootprint(unsigned int *a, unsigned int *b);
  virtual void *CreateObjectFromArgs(void *name, void *name2, int a, int b,
                                     int c, void *name3, void *variant);
  virtual void *CreateObject(void *objectParams);
  virtual void *CreateObjectDirect(void *name, void *objectName, int a3,
                                   int pool, int w1, int w2, int w3,
                                   void *replaceNode, void *variant,
                                   void *lightmaps);
  virtual void *CreateCrustObject(void *name, void *name2, int a3, int a4,
                                  int a5, int a6);
  virtual void *CreateCrustObjectDirect(void *name, void *effectName,
                                        void *target, int a4, int pool, int w1,
                                        int w2, int w3);
  virtual void *CreatePolygonObject(void *points, unsigned int count, int a,
                                    int b);
  virtual void RegisterObject(void *object);
  virtual void UnregisterObject(void *object);
  virtual void *FindByName(void *name);
  virtual void *CreateMergeObject(void *a, void *b, int c, int d, int e);
  virtual void *CreateMergeObjectDirect(void *partNames, void *objectName,
                                        int a3, int pool, int w1, int w2,
                                        int w3);
  virtual void *CreateMergeObjectWithMorph(void *name, int a, int b, int c,
                                           int d);
  virtual void ApplyLightmapToExistingModel(void *object, void *block, int a3,
                                            int pool);
  virtual void *GetMorph(void *out, void *name);
  virtual unsigned char AddObjectMorphTargets(void *object8, void *preset,
                                              int flag);
  virtual unsigned char ExportObjectMorphXml(void *object8, void *name,
                                             void *arg);
  virtual unsigned char ExportObjectMorph(void *object8, void *name, int a,
                                          int b, int c);
  virtual bool FindObjectsByModelName(void *name, void *outVector);
  virtual void *GetObject(int handle);
  virtual void *GetRenderable(int handle);
  virtual bool DestroyObject(void *objectIface, int batched);
  virtual void vf5C();
  virtual void *GetUnitSphereDeviceMesh();
  virtual void *GetUnitBoxDeviceMesh();
  virtual void ReleaseDeviceResources();
  virtual void PurgeExpired();
  virtual void ExportObjectMeshXml(void *modelName, void *dir, void *name);
  virtual void WriteMeshGroupXml(void *stream, void *name, void *a1, void *a2,
                                 void *a3, void *a4, void *a5, void *a6);
  virtual void *OpenMeshXml(void *dir, void *name);
  virtual void CloseMeshXml(void *stream);
  virtual void *FindMesh(void *out, void *name);
  virtual void *FindOrLoadMesh(void *out, void *name, int unused);
  virtual void AddMesh(void *handle);
  virtual void *LoadMesh(void *out, void *name);
  virtual void *FindOrLoadMorph(void *out, void *name, void *device);

  DependencyList dependencies;
  ECBase::ECDynArray<int> list48;
  ECBase::ECDynArray<int> list58;
  ECBase::ECDynArray<int> list68;
  ECBase::ECDynArray<unsigned int> list78;
  Multithreading::Mutex mutex88;
  int unkA8;
  int unkAC;
  Renderer::LightStatePool lightStatePool;
};
} // namespace GraphicsStructures

// FUNCTION: 0x0057B150
GraphicsStructures::GraphicsStructuresManager::GraphicsStructuresManager()
    : mutex88(true, 0), unkA8(0), unkAC(0), lightStatePool(500) {
  dependencies.Load(L"modelhierarchies.fdl");
}
