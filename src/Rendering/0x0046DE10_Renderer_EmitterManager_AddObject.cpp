#include <vector>
#include "Graphics/ISceneSubManager.h"
namespace Renderer { class EmitterManager; }
namespace GraphicsStructures {
struct EmitterSub { int pad0[0x20c/4]; bool flag; };
struct ObjectNodeEmitter {
 int pad0[0x310/4]; EmitterSub* sub;
 int pad1[0x1d0/4]; Renderer::EmitterManager* manager; unsigned int task;
};
}
template<class T> __forceinline T* VectorBegin(std::vector<T>& v) {
 if(v.size()) return &v.front();
 return 0;
}
template<class T> __forceinline T* VectorEnd(std::vector<T>& v) {
 if(v.size()) return &v.back()+1;
 return 0;
}
class SceneNode {
public:
 int pad0[0xa0/4];
 std::vector<GraphicsStructures::ObjectNodeEmitter*> emitters;
};
namespace Renderer {
class EmitterManager : public Graphics::ISceneSubManager {
public:
 void AddObject(void* object);
 int pad0[(0x30-0xc)/4];
 std::vector<unsigned int> tasks;
 int pad1[4];
 std::vector<GraphicsStructures::ObjectNodeEmitter*> splatEmitters;
};
}
// FUNCTION: 0x0046DE10
void Renderer::EmitterManager::AddObject(void* object) {
 SceneNode* node = object ? (SceneNode*)((char*)object-8) : 0;
 for (GraphicsStructures::ObjectNodeEmitter** it = VectorBegin(node->emitters);
      it != VectorEnd(node->emitters); ++it) {
  (*it)->manager = this;
  if ((*it)->sub->flag)
   splatEmitters.push_back(*it);
  object = (void*)(*it)->task;
  tasks.push_back(*(unsigned int*)&object);
 }
}
