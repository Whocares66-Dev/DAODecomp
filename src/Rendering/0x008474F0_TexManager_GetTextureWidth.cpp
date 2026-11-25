namespace Graphics { class TextureInternal; }
#include "SmartData/Attribute.h"
#include "Graphics/TextureInternal.h"  // verified class header (tools/adopt.py)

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
namespace TexManager {
class TextureManager {
 public:
  Multithreading::SynchSafePointer<SmartData::Attribute<Graphics::TextureInternal*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>> FindCachedTexture(void* name);
  static TextureManager* Get();
 };
int GetTextureWidth(void* name);
}
// FUNCTION: 0x008474F0
int TexManager::GetTextureWidth(void* name)
{
 TextureManager* tm = TextureManager::Get();
 Multithreading::SynchSafePointer<SmartData::Attribute<Graphics::TextureInternal*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>> local = tm->FindCachedTexture(name);
 if (!local.target) {
  return -1;
 } else {
  SmartData::Attribute<Graphics::TextureInternal*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = local.operator->();
  Graphics::TextureInternal* src = a->Get();
  if (src) {
   return src->GetWidth();
  }
  return -1;
 }
}

