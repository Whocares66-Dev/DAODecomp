#include "Graphics/Texture.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointer.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "Map.h"
namespace SmartData { class Attribute { public: int Get(); }; }
extern ECBase::ECString g_defaultMissingTextureName;
namespace TexManager {
class TextureManager : public Graphics::IMemoryFootprint {
public:
 typedef Multithreading::SynchSafePointer<Graphics::Texture> TexturePtr;
 typedef Map<ECBase::ECString,TexturePtr> TextureMap;
 TextureMap map04,map34;
 int pad64[(0xb0-0x64)/4]; Multithreading::Mutex mutexB0;
 TexturePtr Load(const ECBase::ECString&,int,unsigned char);
 virtual void GetMemoryFootprint(int*,int*);
};
}
// FUNCTION: 0x00846680
void TexManager::TextureManager::GetMemoryFootprint(int* outA,int* outB) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 *outA=0; *outB=0;
 TexturePtr missing=Load(g_defaultMissingTextureName,1,0);
 int attr=((SmartData::Attribute*)missing.Get())->Get();
 unsigned char found=0;
 int x,y;
 TextureMap::Iterator i;
 for(map04.Begin(i);i.valid;map04.Next(i)) {
  *outA+=map04.Key(i).length()*2;
  const TexturePtr& ptr=map04.Value(i);
  if(ptr.target) {
   if(((SmartData::Attribute*)const_cast<TexturePtr&>(ptr).Get())->Get()==attr) {
    if(found==1) continue;
    found=1;
   }
   const_cast<TexturePtr&>(ptr).Get()->GetMemoryFootprint(&x,&y);
   *outA+=x; *outB+=y;
  }
 }
 for(map34.Begin(i);i.valid;) {
  *outA+=map04.Key(i).length()*2;
  const TexturePtr& ptr=map34.Value(i);
  if(ptr.target) {
   if(((SmartData::Attribute*)const_cast<TexturePtr&>(ptr).Get())->Get()==attr) {
    if(found==1) { map04.Next(i); continue; }
    found=1;
   }
   const_cast<TexturePtr&>(ptr).Get()->GetMemoryFootprint(&x,&y);
   *outA+=x; *outB+=y;
  }
  map34.Next(i);
 }
}

