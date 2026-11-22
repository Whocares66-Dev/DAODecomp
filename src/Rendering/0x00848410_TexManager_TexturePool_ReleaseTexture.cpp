#include <stddef.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <Multithreading/ScopedLock.h>
namespace TexManager {
class Texture {
public:
 virtual ~Texture();
 virtual void f04(); virtual void f08(); virtual void f0c();
 virtual int f10(); virtual int f14(); virtual void f18(); virtual void f1c();
 virtual int f20(); virtual int f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual bool f50();
 unsigned GetDword_0x8();
 int pad04[6]; bool unk1C;
};
struct PoolEntry { Texture* texture; bool free; };
extern bool g_texturePoolEnabled;
}
namespace std { template<class T> struct vector {
 int pad; T* first; T* last; T* end; static T s_default;
 unsigned VectorSize_Shift3(); void VectorEraseAt(unsigned);
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 __forceinline T& CheckedAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if (i < size()) return CheckedAt(i); return s_default; }
}; }

namespace TexManager {
struct Shape { int a,b,c,d,e; };
struct Node { int pad[8]; std::vector<PoolEntry> entries; };
struct Iterator { struct Container { int pad; Node* end; } * container; Node* node; bool found; };
class TexturePool {
public:
 int pad0[5]; int map[12]; int mutex[8]; int unk64; int pooledBytes; int freeCount;
 void DestroyFreeTextures(int); void SubtractTextureSize(Texture*); Iterator* FindShapeList(Iterator*, const int*); void ReleaseTexture(void*);
};
}
namespace Graphics { class GraphicsDriver { public: virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5C(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6C(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7C(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8C(); virtual void f90(); virtual void f94(); virtual void f98(); virtual void f9C(); virtual void fA0(); virtual void fA4(); virtual void fA8(); virtual void fAC(); virtual void fB0(); virtual void fB4(); virtual void fB8(); virtual void fBC(); virtual void fC0(); virtual void DestroyTexture(TexManager::Texture*); }; GraphicsDriver* GetSubmitDriver(); }
// FUNCTION: 0x00848410
void TexManager::TexturePool::ReleaseTexture(void* ptr)
{
 Texture* texture = (Texture*)ptr;
 if (!g_texturePoolEnabled) { if (texture) delete texture; return; }
 if (pooledBytes >= 0x9600000) DestroyFreeTextures(10);
 Shape shape;
 shape.a=texture->f10(); shape.b=texture->f14(); shape.c=texture->GetDword_0x8(); shape.d=texture->f20(); shape.e=texture->f24();
 Multithreading::ScopedLock lock(mutex,false); lock.Lock(-1);
 Iterator result;
 Iterator* it = ((TexturePool*)map)->FindShapeList(&result, &shape.a);
 Iterator::Container* container=it->container; Node* node=it->node;
 if (it->found) {

  if (!container) _invalid_parameter_noinfo();
  if (node==container->end) _invalid_parameter_noinfo();
  std::vector<PoolEntry>* entries=&node->entries;
  for (unsigned i=0; i<entries->VectorSize_Shift3(); ++i) {
   if ((*entries)[i].texture==texture) {
    if ((*entries)[i].texture && (*entries)[i].texture->f50()) { (*entries)[i].free=true; ++freeCount; }
    else {
     (*entries)[i].texture->unk1C=false;
     SubtractTextureSize((*entries)[i].texture);
     Graphics::GraphicsDriver* driver=Graphics::GetSubmitDriver();
     driver->DestroyTexture((*entries)[i].texture);
     entries->VectorEraseAt(i);
    }
    break;
   }
  }
 }
}

