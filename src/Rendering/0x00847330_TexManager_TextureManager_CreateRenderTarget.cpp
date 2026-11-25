#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include <string.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Graphics/Texture2D.h"  // verified class header (tools/adopt.py)
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Graphics { class Texture2D; }
namespace SmartData { class Attribute { public: Graphics::Texture2D* Get(); }; }


namespace TexManager { class TextureManager { public: int pad[0xb0/4]; Multithreading::Mutex mutexB0; Multithreading::SynchSafePointer<Graphics::Texture> CreateTexture(void*,int,int,int,int,int); Multithreading::SynchSafePointer<Graphics::Texture> CreateRenderTarget(void*,int,int,int,int,unsigned char,unsigned char,unsigned char); }; }
// FUNCTION: 0x00847330
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::CreateRenderTarget(void* name, int width, int height, int format, int unused, unsigned char clear, unsigned char flagA, unsigned char flagB) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 Graphics::GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
 if (!dev) return Multithreading::SynchSafePointer<Graphics::Texture>(0);
 Multithreading::SynchSafePointer<Graphics::Texture> tmp = CreateTexture(name,width,height,format,8,unused);
 if (!tmp.target) return Multithreading::SynchSafePointer<Graphics::Texture>(0);
 if (flagB) {
  RECT rc; rc.left = 0; rc.top = 0; rc.bottom = height; rc.right = width;
  Graphics::LockedRect lr;
  Graphics::Texture2D* surf = ((SmartData::Attribute*)tmp.Get())->Get();
  surf->LockLevel(0,(int*)&rc,&lr,0);
  memset(lr.bits,0,lr.pitch*height);
  surf->UnlockLevel(0);
 }
 int mode = flagA ? 1 : (clear ? 2 : 0);
 void* val = dev->CreateTextureRenderTarget(((SmartData::Attribute*)tmp.Get())->Get(),mode,0x1c);
 ((SmartData::Attribute*)tmp.Get())->Get()->nativeTexture = val;
 return tmp;
}



