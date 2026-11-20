namespace Graphics {
class TextureInternal {
public:
 virtual ~TextureInternal();
 virtual void Get();
 virtual void BindToStageIfValid();
 virtual void BindToStage();
 virtual int vf10();
 virtual int vf14();
};
}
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
 static int GetTextureHeight(void* name);
};
// FUNCTION: 0x008475B0
int TexManager::GetTextureHeight(void* name)
{
 TextureManager* tm = TextureManager::Get();
 Multithreading::SynchSafePointer<SmartData::Attribute> local = tm->FindCachedTexture(name);
 if (!local.target) {
  return -1;
 } else {
  SmartData::Attribute* a = local.operator->();
  Graphics::TextureInternal* src = a->Get();
  if (src) return src->vf14();
  return -1;
 }
}
