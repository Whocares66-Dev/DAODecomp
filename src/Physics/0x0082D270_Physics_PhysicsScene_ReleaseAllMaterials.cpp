#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>
#include <Multithreading/ScopedLock.h>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 void Clear(bool freeMemory);
 __forceinline T* Begin() { return empty() ? 0 : &front(); }
 __forceinline T* End() { if (!empty()) return &back()+1; return 0; }
};
}
namespace stdext { template<class K,class V> class hash_map { public: int pad[12]; void clear(); }; }
namespace std { template<class T> class _Tree { public: int unk0; int* head; unsigned size; void _Erase(void*); }; }
namespace Physics {
class PhysicsScene {
public:
 int unk0;
 Multithreading::Mutex mutex;
 NxScene* nxScene;
 int pad28[2];
 std::_Tree<std::wstring> tree30;
 int pad3c[8];
 stdext::hash_map<int,int> hash5c;
 ECBase::ECDynArray<unsigned int> vec8c;
 void ReleaseAllMaterials();
};
}
// FUNCTION: 0x0082D270
void Physics::PhysicsScene::ReleaseAllMaterials() {
 Multithreading::ScopedLock lock(&mutex,false);
 lock.Lock(-1);
 for(unsigned int* cur=vec8c.Begin();cur!=vec8c.End();++cur) {
  nxScene->releaseMaterial(*(NxMaterial*)*cur);
 }
 vec8c.Clear(false);
 hash5c.clear();
 std::_Tree<std::wstring>* tree=&tree30;
 tree->_Erase((void*)tree->head[1]);
 tree->head[1]=(int)tree->head;
 tree->size=0;
 tree->head[0]=(int)tree->head;
 tree->head[2]=(int)tree->head;
}


