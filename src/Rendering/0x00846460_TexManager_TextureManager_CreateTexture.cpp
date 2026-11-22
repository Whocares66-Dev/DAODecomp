#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
// Texture.h carries a legacy Mutex declaration; isolate it from the verified Mutex.
#define Mutex TextureHeaderMutex
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#undef Mutex
namespace Multithreading {


template<class T> class SynchSafePointer { public: T* target; int unk4; SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() { Release(); } void Release(); T* GetDword_0x0(); };
}
class GraphicsDriver { public:
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
virtual void vf35();
virtual void vf36();
virtual void vf37();
virtual void vf38();
virtual void vf39();
virtual void vf40();
virtual void vf41();
virtual void vf42();
virtual void vf43();
virtual void* CreateTexture2D(int,int,int,int,int,int);
};
namespace D3DDriver { class D3DGraphicsDriverManager { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual GraphicsDriver* GetDevice(); static D3DGraphicsDriverManager* Get(); }; }
namespace TexManager { class TextureManager { public: int pad[0xb0/4]; Multithreading::Mutex mutexB0; Multithreading::SynchSafePointer<Graphics::Texture> CreateTexture(void*,int,int,int,int,int); Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(void*); void AddCreatedTexture(void*,void*); }; }
// Preserve the original out-of-line setter call while using the header field.
class TextureNativeAccess {
public:
 __declspec(noinline) void SetNativeTexture(void* native) {
  reinterpret_cast<Graphics::Texture*>(this)->nativeTexture = static_cast<Graphics::NativeTexture*>(native);
 }
};
// FUNCTION: 0x00846460
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::CreateTexture(void* name,int width,int height,int mips,int format,int usage) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
 Multithreading::SynchSafePointer<Graphics::Texture> found = FindCachedTexture(name);
 if (found.target) return Multithreading::SynchSafePointer<Graphics::Texture>(0);
 void* result = dev->CreateTexture2D(width,height,mips,format,usage,1);
 Multithreading::SynchSafePointer<Graphics::Texture> obj(new Graphics::Texture());
 reinterpret_cast<TextureNativeAccess*>(obj.GetDword_0x0())->SetNativeTexture(result);
 if (obj.target) { AddCreatedTexture(name,&obj); return obj; }
 return Multithreading::SynchSafePointer<Graphics::Texture>(0);
}
