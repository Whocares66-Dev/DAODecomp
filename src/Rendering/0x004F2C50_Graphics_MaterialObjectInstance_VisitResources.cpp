#include "Graphics/MaterialSemantic.h"
void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialObject { public: virtual ~MaterialObject(); virtual void GetMemoryFootprint(int*,int*); virtual void VisitResources(void*); }; }
class ResourceHandle { public: Graphics::MaterialObject* target; unsigned weak; Graphics::MaterialObject* Get(); };
namespace std {
template<class T> class _Tree {
public:
 struct Node { Node* left; Node* parent; Node* right; unsigned key; T second; char color; char isNil; };
 int unk0; Node* head; unsigned count;
 struct const_iterator {
  const _Tree* cont; Node* node;
  const_iterator() {}
  const_iterator(Node* n,const _Tree* t):cont(t),node(n) {}
  const T& get() const { if(!cont) _invalid_parameter_noinfo(); if(node==cont->head) _invalid_parameter_noinfo(); return node->second; }
  __declspec(noinline) void _Inc(){
 if(!cont) _invalid_parameter_noinfo();
 if(node->isNil) _invalid_parameter_noinfo();
 else if(!node->right->isNil){node=node->right;while(!node->left->isNil)node=node->left;}
 else {Node* n;while(!(n=node->parent)->isNil && node==n->right)node=n;node=n;}
 }
  const_iterator& operator++(){_Inc();return *this;}
  bool operator!=(const const_iterator& r) const { if(!cont || cont!=r.cont) _invalid_parameter_noinfo(); return node!=r.node; }
 };
 const_iterator begin()const {return const_iterator(head->left,this);}
 const_iterator end()const {return const_iterator(head,this);}
 unsigned size()const{return count;}
};
}
namespace Graphics {
struct TextureParameterMap { std::_Tree<ResourceHandle> map; unsigned defaultKey; ResourceHandle dflt; };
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
struct TexIter {
 std::_Tree<ResourceHandle>::const_iterator it;
 bool valid;
 TexIter(){}
 ResourceHandle& get(ResourceHandle& dflt){return valid?const_cast<ResourceHandle&>(it.get()):dflt;}
};
}
// FUNCTION: 0x004F2C50
void Graphics::MaterialObjectInstance::VisitResources(void* sink){
 TexIter c;
 if(res.target){ MaterialObject* p=res.Get(); p->VisitResources(sink); }
 if(semantic) semantic->NotifyPasses(sink);
 if(sem3c) sem3c->NotifyPasses(sink);
 MaterialObjectInstance* instance=inst44;
 if(instance) instance->VisitResources(sink);
 std::_Tree<ResourceHandle>* map=&textureParameters.map;
 c.it.cont=0; c.it.node=0;
 if(map->size()){
  c.it=map->begin(); c.valid=true;
  do {
   if(c.get(textureParameters.dflt).target){MaterialObject* p=c.get(textureParameters.dflt).Get();p->VisitResources(sink);}
   if(!c.valid)break;
   ++c.it;
  }while(c.it!=textureParameters.map.end() && c.valid);
 }
}
