#include "std/_Tree/const_iterator.h"
#include "ResourceHandle.h"
// Isolate legacy helper declarations that collide with the SDK and handle header.
#define wstring MaterialSemanticWideString
#include "Graphics/MaterialSemantic.h"
#undef wstring
#define ResourceHandle TextureParameterResourceHandle
#include "Graphics/TextureParameterMap.h"
#undef ResourceHandle
void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialObject { public: virtual ~MaterialObject(); virtual void GetMemoryFootprint(int*,int*); virtual void VisitResources(void*); }; }
class ResourceHandleAccess : public ResourceHandle {
public:
 Graphics::MaterialObject* Get();
};
namespace Graphics {
class MaterialObjectInstance : public IMemoryFootprint {
public:
 virtual ~MaterialObjectInstance();
 virtual bool Render(void*,void*,void*);
 virtual void VisitResources(void*);
 ResourceHandle res;
 MaterialSemantic* semantic;
 int pad10[11];
 MaterialSemantic* sem3c;
 int unk40;
 MaterialObjectInstance* inst44;
 int unk48;
 TextureParameterMap textureParameters;
};
typedef std::map<unsigned int, Multithreading::SynchSafePointer<int> > TextureMap;
struct TexIter {
 TextureMap::const_iterator it;
 bool valid;
 TexIter(){}
 ResourceHandleAccess& get(TextureParameterResourceHandle& dflt){return valid?reinterpret_cast<ResourceHandleAccess&>(const_cast<Multithreading::SynchSafePointer<int>&>(it->second)):reinterpret_cast<ResourceHandleAccess&>(dflt);}
};
}
// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(void* sink){

 ResourceHandleAccess* handle=static_cast<ResourceHandleAccess*>(&res);
 if(handle->target){ MaterialObject* p=handle->Get(); p->VisitResources(sink); }
 if(semantic) semantic->NotifyPasses(sink);
 if(sem3c) sem3c->NotifyPasses(sink);
 MaterialObjectInstance* instance=inst44;
 if(instance) instance->VisitResources(sink);
 TexIter c;
 const TextureMap* map=&textureParameters;

 if(map->size()){
  c.it=map->begin(); c.valid=true;
  do {
   if(c.get(textureParameters.defaultValue).target){MaterialObject* p=c.get(textureParameters.defaultValue).Get();p->VisitResources(sink);}
   if(!c.valid)break;
   ++c.it;
  }while(c.it!=static_cast<const TextureMap&>(textureParameters).end() && c.valid);
 }
}



