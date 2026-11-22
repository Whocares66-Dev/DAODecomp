#include "Graphics/TextureInternal.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class Attribute {
public:
 Graphics::TextureInternal* Get();
};
}
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
 T* target;
 int unk04;
 T* operator->();
 void Release();
 ~SynchSafePointer() { Release(); }
};
}
class TexManager {
public:
 class TextureManager {
 public:
  Multithreading::SynchSafePointer<SmartData::Attribute> FindCachedTexture(void* name);
  static TextureManager* Get();
 };
 static int GetTextureWidth(void* name);
};
// FUNCTION: 0x008474F0
int TexManager::GetTextureWidth(void* name)
{
 TextureManager* tm = TextureManager::Get();
 Multithreading::SynchSafePointer<SmartData::Attribute> local = tm->FindCachedTexture(name);
 if (!local.target) {
  return -1;
 } else {
  SmartData::Attribute* a = local.operator->();
  Graphics::TextureInternal* src = a->Get();
  if (src) {
   typedef int (__thiscall *GetWidth)(Graphics::TextureInternal*);
   return reinterpret_cast<GetWidth>((*reinterpret_cast<void***>(src))[4])(src);
  }
  return -1;
 }
}

