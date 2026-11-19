extern "C" void __cdecl _invalid_parameter_noinfo();
class Graphics {
public:
 class MaterialStateOverride { public: bool IsIdle(); void End(); void Reset(int); void AddState(int,int); };
 class IRenderableNode {
 public:
  virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual Graphics* f18();
  int pad4[8]; unsigned flags;
  void SyncUmbraProperties(unsigned);
 };
 int pad0[0xb4/4]; MaterialStateOverride state;
 bool SetMaterialOpacity(int, float);
};
namespace std {
 template<class T> class vector {
 public:
  void* proxy; T* first; T* last; T* end;
  vector(int); void _Tidy() throw(); ~vector() { _Tidy(); }
  unsigned size() const { if (first == 0) return 0; return last - first; }
  bool empty() const { return size() == 0; }
  T& at0() { T* p=first; if (first>last) _invalid_parameter_noinfo(); if (p>=last) _invalid_parameter_noinfo(); return *p; }
  T* data() { if (!empty()) return &at0(); return 0; }
 };
}
class AnimModelInstance {
 public:
  virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(int,std::vector<void*>*); virtual void f6c(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void f90(); virtual void f94(); virtual void f98(); virtual void f9c(int); virtual void fa0(int);
 };
class AnimBase { public: bool ApplyModelOpacity(AnimModelInstance*,float,bool);
};
// FUNCTION: 0x00A61280
bool AnimBase::ApplyModelOpacity(AnimModelInstance* model,float opacity,bool flag)
{
 static float s_lastOpacity;
 std::vector<void*> nodes(0);
 if (model) {
 model->f68(1,&nodes);
 if (opacity < 0.0f) opacity=0.0f;
 s_lastOpacity=opacity;
 Graphics::IRenderableNode** list=(Graphics::IRenderableNode**)nodes.data();
 unsigned count=nodes.size();
 if (opacity < 1.0f) {
  unsigned bits=0x10; if (flag) bits=0x80010;
  for(unsigned i=0;i<count;++i) {
   Graphics::MaterialStateOverride* state=&list[i]->f18()->state;
   if (!((Graphics*)state)->SetMaterialOpacity(4,opacity)) {
    if (state->IsIdle()) {
     state->Reset(4); state->AddState(11,1); state->AddState(5,12); state->AddState(6,13);
     ((Graphics*)state)->SetMaterialOpacity(4,opacity);
     Graphics::IRenderableNode* node=list[i]; unsigned old=node->flags; unsigned value=old|bits; node->flags=value;
     if (value != old) node->SyncUmbraProperties(old);
    }
   } else {
    Graphics::IRenderableNode* node=list[i]; unsigned old=node->flags; unsigned value=old|bits; node->flags=value;
    if (value != old) node->SyncUmbraProperties(old);
    if (!flag && (list[i]->flags & 0x80000)) {
     node=list[i]; old=node->flags; value=old & ~0x80000; node->flags=value;
     if (value != old) node->SyncUmbraProperties(old);
    }
   }
  }
  model->fa0(0x4000);
 } else {
  unsigned count2=nodes.size(); list=nodes.empty() ? 0 : (Graphics::IRenderableNode**)&nodes.at0();
  for(unsigned i=0;i<count2;++i) {
   Graphics* g=list[i]->f18(); ((Graphics::MaterialStateOverride*)((char*)g + 0xb4))->End();
   Graphics::IRenderableNode* node=list[i]; unsigned old=node->flags; unsigned value=old & ~0x80010; node->flags=value;
   if (value != old) node->SyncUmbraProperties(old);
  }
  model->f9c(0x4000);
 }
 return true;
 }
 return false;
}

