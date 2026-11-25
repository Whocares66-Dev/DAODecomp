#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
#include "Stub.h"

namespace TexManager { class TextureManager { public: int pad[0xb0/4]; Multithreading::Mutex mutexB0; Multithreading::SynchSafePointer<Graphics::Texture> CreateTexture(void*,int,int,int,int,int); Multithreading::SynchSafePointer<Graphics::Texture> FindCachedTexture(void*); void AddCreatedTexture(void*,void*); }; }
// FUNCTION: 0x00846460
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::TextureManager::CreateTexture(void* name,int width,int height,int mips,int format,int usage) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 Graphics::GraphicsDriver* dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
 Multithreading::SynchSafePointer<Graphics::Texture> found = FindCachedTexture(name);
 if (found.target) return Multithreading::SynchSafePointer<Graphics::Texture>(0);
 void* result = dev->CreateTexture2D(width,height,mips,format,usage,1);
 Multithreading::SynchSafePointer<Graphics::Texture> obj(new Graphics::Texture());
 ((Stub*)obj.Get())->SetDword_0xC(result);
 if (obj.target) { AddCreatedTexture(name,&obj); return obj; }
 return Multithreading::SynchSafePointer<Graphics::Texture>(0);
}
