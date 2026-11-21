#include <windows.h>
#include <string.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Graphics/LockedRect.h"  // verified class header (tools/adopt.py)
namespace Graphics { class Texture2D; }
namespace SmartData { class Attribute { public: Graphics::Texture2D* Get(); }; }
namespace Graphics { class Texture {};  }
namespace Graphics { class Texture2D { public: virtual void vf0();virtual void vf1();virtual void vf2();virtual void vf3();virtual void vf4();virtual void vf5();virtual void vf6();virtual void vf7();virtual void vf8();virtual void vf9();virtual void vf10();virtual void vf11();virtual void vf12();virtual void vf13();virtual void vf14();virtual void vf15();virtual void vf16();virtual void vf17();virtual void vf18();virtual void vf19();virtual void vf20();virtual void LockLevel(int,RECT*,LockedRect*,int); virtual void UnlockLevel(int); int unk4[4]; void* renderTarget; }; }
namespace Multithreading {


template<class T> class SynchSafePointer { public: T* target; int unk4; SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); ~SynchSafePointer() { Release(); } void Release(); SmartData::Attribute* GetDword_0x0(); };
}
class GraphicsDriver { public:virtual void vf1();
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
virtual void vf44();
virtual void vf45();
virtual void vf46();
virtual void vf47();
virtual void vf48();
virtual void vf49();
virtual void vf50();
virtual void vf51();
virtual void vf52();
virtual void vf53();
virtual void* CreateTextureRenderTarget(void*, int, int);
};
namespace D3DDriver { class D3DGraphicsDriverManager { public: virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual GraphicsDriver* GetDevice(); static D3DGraphicsDriverManager* Get(); }; }
namespace TexManager { class TextureManager { public: int pad[0xb0/4]; Multithreading::Mutex mutexB0; Multithreading::SynchSafePointer<Graphics::Texture> CreateTexture(void*,int,int,int,int,int); Multithreading::SynchSafePointer<Graphics::Texture> CreateRenderTarget(void*,int,int,int,int,unsigned char,unsigned char,unsigned char); }; }
// FUNCTION: 0x00847330
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::CreateRenderTarget(void* name, int width, int height, int format, int unused, unsigned char clear, unsigned char flagA, unsigned char flagB) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetDevice();
 if (!dev) return Multithreading::SynchSafePointer<Graphics::Texture>(0);
 Multithreading::SynchSafePointer<Graphics::Texture> tmp = CreateTexture(name,width,height,format,8,unused);
 if (!tmp.target) return Multithreading::SynchSafePointer<Graphics::Texture>(0);
 if (flagB) {
  RECT rc; rc.left = 0; rc.top = 0; rc.bottom = height; rc.right = width;
  Graphics::LockedRect lr;
  Graphics::Texture2D* surf = tmp.GetDword_0x0()->Get();
  surf->LockLevel(0,&rc,&lr,0);
  memset(lr.bits,0,lr.pitch*height);
  surf->UnlockLevel(0);
 }
 int mode = flagA ? 1 : (clear ? 2 : 0);
 void* val = dev->CreateTextureRenderTarget(tmp.GetDword_0x0()->Get(),mode,0x1c);
 tmp.GetDword_0x0()->Get()->renderTarget = val;
 return tmp;
}



