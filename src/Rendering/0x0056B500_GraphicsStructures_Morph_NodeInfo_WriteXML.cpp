#include "Graphics/IMemoryFootprint.h"
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring { int pad[5]; unsigned length; int capacity; wstring(const wstring&); ~wstring(); };
struct ios_base { virtual ~ios_base(); int pad[9]; void clear(int, bool); };
template<class T> struct char_traits;
template<class T, class U> struct basic_ios : ios_base { void* unk28; void clear(int state=0, bool reraise=false) { ios_base::clear(unk28 == 0 ? state | 4 : state, reraise); } };
template<class T, class U> class basic_ostream { public: basic_ostream& operator<<(float); basic_ostream& operator<<(unsigned); };
typedef basic_ostream<wchar_t, char_traits<wchar_t> > wostream;
wostream& operator<<(wostream&, const char*);
}
class WideStringStream : public virtual std::basic_ios<wchar_t,std::char_traits<wchar_t> > {
public:
 int pad0;
 std::wostream stream;
 WideStringStream* ResetWideStringStream(std::wstring);
};
struct Vector3 { float x,y,z; static Vector3* Zero(); static int Equals(const Vector3*,const Vector3*); static bool NotEquals(const Vector3*,const Vector3*); };

namespace Math {  }
namespace Graphics { class Texture; class IResourceVisitable; }
namespace Multithreading { template<class T> struct SynchSafePointer { int pad[2]; }; }
namespace std {
template<class T> struct vector {
 int proxy; T* first; T* last; T* end;
 unsigned size() const;
};
template<class K, class V> struct _Tmap_traits {};
template<class Traits> struct _Tree {
 struct _Node { _Node *left, *parent, *right; unsigned key; typename Traits::value_type value; };
 struct const_iterator {
  const _Tree* owner; _Node* node;
  __forceinline const_iterator() : owner(0),node(0) {}
  __forceinline const_iterator(const _Tree* c,_Node* n) : owner(c),node(n) {}
  __declspec(noalias) void _Inc();
  __forceinline _Node* checked(const _Tree* container) const {
   if (!container) _invalid_parameter_noinfo();
   if (node == container->head) _invalid_parameter_noinfo();
   return node;
  }
  bool operator!=(const const_iterator& other) const {
   if (!owner || owner != other.owner) _invalid_parameter_noinfo();
   return node != other.node;
  }
 };
 int proxy; _Node* head; unsigned count;
 __forceinline _Node*& _Lmost() const { return head->left; }
 const_iterator begin() const { return const_iterator(this,_Lmost()); }
 const_iterator end() const { return const_iterator(this,head); }
};
template<class K, class V> struct _Tmap_traits<K,V*> { typedef V* value_type; };
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
 static T s_default;
 unsigned checkedSize() const { return this->first == 0 ? 0 : unsigned(this->last-this->first); }
 T& atOffset(unsigned i,unsigned offset) const {
  if (!(i < checkedSize())) _invalid_parameter_noinfo();
  return *(T*)((char*)this->first + offset);
 }
 __forceinline T& At(unsigned i, unsigned offset) const {
  if (i < checkedSize()) return atOffset(i,offset);
  return s_default;
 }
};
}
template<class K,class V> struct Map {
 struct Traits { typedef V value_type; };
 typedef std::_Tree<Traits> Tree;
 Tree map;
 K defaultKey; V defaultValue;
 __forceinline unsigned Size() const {return map.count;}
 struct Iterator { typename Tree::const_iterator current; bool valid; };
 __forceinline void Begin(Iterator& i) const { i.current=map.begin(); i.valid=true; }
 __forceinline void Next(Iterator& i) const { if (i.valid) { i.current._Inc(); if (!(i.current != map.end())) i.valid=false; } }
 __forceinline const K& Key(const Iterator& i) const { return i.valid ? i.current.checked(i.current.owner)->key : defaultKey; }
 __forceinline const V& Value(const Iterator& i) const { return i.valid ? i.current.checked(i.current.owner)->value : defaultValue; }

};
namespace Graphics {
class MaterialObject {
public:
 int pad0[0x78/4];
 Map<unsigned, Multithreading::SynchSafePointer<Texture> > textureDefaults;
 Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
 Map<unsigned, Math::VectorUA4f> vector4Defaults;
 Map<unsigned, float> floatDefaults;
};
class MaterialParameterNames {
public:
 static MaterialParameterNames* Get();
 const std::wstring& GetName(unsigned);
};
class GraphicsDriver {
public:
 virtual void vf0();
 virtual void vf1();
 virtual void vf2();
 virtual void vf3();
 virtual void vf4();
 virtual void vf5();
 virtual void vf6();
 virtual void vf7();
 virtual void vf8();
 virtual void vf9();
 virtual void vfA();
 virtual void vfB();
 virtual void vfC();
 virtual void vfD();
 virtual void vfE();
 virtual void vfF();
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
 virtual void vf1A();
 virtual void vf1B();
 virtual void vf1C();
 virtual void vf1D();
 virtual void vf1E();
 virtual void vf1F();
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
 virtual void vf2A();
 virtual void vf2B();
 virtual void vf2C();
 virtual void vf2D();
 virtual void vf2E();
 virtual void vf2F();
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
 virtual void vf3A();
 virtual void vf3B();
 virtual void vf3C();
 virtual void vf3D();
 virtual void vf3E();
 virtual void vf3F();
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
 virtual void vf4A();
 virtual void vf4B();
 virtual void vf4C();
 virtual void vf4D();
 virtual void vf4E();
 virtual void vf4F();
 virtual void vf50();
 virtual void vf51();
 virtual void vf52();
 virtual void vf53();
 virtual void vf54();
 virtual void vf55();
 virtual void* LockBuffer(IResourceVisitable*, unsigned, unsigned, unsigned);
 virtual void UnlockBuffer(IResourceVisitable*);
};
}
namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
 virtual ~D3DGraphicsDriverManager();
 virtual void AcquireGraphicsDriver();
 virtual void ReleaseDriver();
 virtual void Initialize();
 virtual void Shutdown();
 virtual void vf14();
 virtual void DestroyDriver();
 virtual Graphics::GraphicsDriver* GetCurrentDriver();
 static D3DGraphicsDriverManager* Get();
};
}
namespace TexManager {
class TextureManager {
public:
 static TextureManager* Get();
 const std::wstring& FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture>&);
};
}
namespace GraphicsStructures {
struct VertexElement { int stream; unsigned offset; int type,usage,usageIndex,extra; };
unsigned __cdecl GetVertexStride(VertexElement*);
}
namespace GraphicsStructures { namespace Morph {
class NodeInfo : public Graphics::IMemoryFootprint {
public:
 Vector3 translation;
 Graphics::IResourceVisitable* unk10;
 GraphicsStructures::VertexElement* unk14;
 unsigned unk18;
 bool unk1C;
 Graphics::MaterialObject* material;
 void WriteXML(WideStringStream*, const std::wstring&);
};
} }
static __forceinline WideStringStream* text(WideStringStream* s, const char* v) { s->clear(); std::operator<<(s->stream,v); return s; }
static __forceinline void number(WideStringStream* s, float v) { s->clear(); s->stream << v; }
static __forceinline WideStringStream* refNumber(WideStringStream* s, const float& v) { number(s,v); return s; }
namespace GraphicsStructures { namespace Morph {
// FUNCTION: 0x0056B500
void NodeInfo::WriteXML(WideStringStream* stream, const std::wstring& name) {
 if ((char)Vector3::Equals(&translation, Vector3::Zero()) == 0 || (unk10 && unk1C) || material) {
  text(text(stream, "<MeshHierarchy Name=\"")->ResetWideStringStream(name), "\">\n");
  if (Vector3::NotEquals(&translation, Vector3::Zero())) {
   text(stream, "<Translation>\n<![CDATA[");
   number(stream, translation.x); text(stream," ");
   number(stream, translation.y); text(stream," ");
   number(stream, translation.z); text(stream," 1.0 ]]>\n</Translation>\n");
  }

  if (unk10 && unk1C) {
   for (GraphicsStructures::VertexElement* element = unk14; element->stream != -1; ++element) {
    if (element->type == 3 && element->usage == 0 && element->usageIndex == 0) {
     unsigned stride = GraphicsStructures::GetVertexStride(element);
     Graphics::GraphicsDriver* driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
     char* data = (char*)driver->LockBuffer(unk10,0,unk18*stride,2);
     if (data) {
      text(stream,"<Data Semantic=\"POSITION\" Type=\"Float4\" ElementCount=\"");
      unsigned count=unk18;
      stream->clear(); stream->stream << count;
      text(stream,"\">\n<![CDATA[");
      unsigned i=0;
      if (unk18>0) { unsigned offset=0; do {
       const float* values=(const float*)(data+element->offset+offset);
       for (int j=0;j<4;++j) { number(stream,values[j]); text(stream," "); }
       text(stream,"\n");
       offset+=stride;
       ++i;
      } while(i<unk18); }
      text(stream,"]]>\n</Data>\n");
      Graphics::GraphicsDriver* driver=D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
      driver->UnlockBuffer(unk10);
     }
     break;
    }
   }
  }
  if (material) {
   const Map<unsigned,ECBase::ECDynArray<Math::VectorUA4f> >& arrays=material->vector4ArrayDefaults;
   const Map<unsigned,Math::VectorUA4f>& vectors=material->vector4Defaults;
   const Map<unsigned,float>& floats=material->floatDefaults;
   const Map<unsigned,Multithreading::SynchSafePointer<Graphics::Texture> >& textures=material->textureDefaults;
   if (arrays.Size() || vectors.Size() || floats.Size() || textures.Size()) {
    text(stream,"<MaterialObjectParameters>\n");


    {
     Map<unsigned,Multithreading::SynchSafePointer<Graphics::Texture> >::Iterator it;
     it.current.owner=0; it.current.node=0;
     if (textures.Size()) {
      for (textures.Begin(it); it.valid; textures.Next(it)) {
       const std::wstring& key=Graphics::MaterialParameterNames::Get()->GetName(textures.Key(it));
       const std::wstring& resource=TexManager::TextureManager::Get()->FindNameByTexture(textures.Value(it));
       if (resource.length) {
        text(text(text(stream,"\t<texture Name=\"")->ResetWideStringStream(key),"\" ResName=\"")->ResetWideStringStream(resource),"\" />\n");
       }
      }
     }
    }
    {
     Map<unsigned,ECBase::ECDynArray<Math::VectorUA4f> >::Iterator it;
     it.current.owner=0; it.current.node=0;
     if (arrays.Size()) {
      for (arrays.Begin(it); it.valid; arrays.Next(it)) {
       const std::wstring& key=Graphics::MaterialParameterNames::Get()->GetName(arrays.Key(it));
       const ECBase::ECDynArray<Math::VectorUA4f>& value=arrays.Value(it);
       text(text(stream,"\t<vector4farray Name=\"")->ResetWideStringStream(key),"\" value=\"");
       unsigned i=0;
       if(value.size()>0) { unsigned offset=0; do {
        const Math::VectorUA4f& w=value.At(i,offset);
        const Math::VectorUA4f& z=value.At(i,offset);
        const Math::VectorUA4f& y=value.At(i,offset);
        const Math::VectorUA4f& x=value.At(i,offset);
        number(stream,x.x); text(stream," "); number(stream,y.y); text(stream," ");
        number(stream,z.z); text(stream," "); number(stream,w.w); text(stream," ");
        ++i; offset+=16;
       } while(i<value.size()); }
       text(stream,"\"/>\n");
      }
     }
    }
    {
     Map<unsigned,Math::VectorUA4f>::Iterator it;
     it.current.owner=0; it.current.node=0;
     if (vectors.Size()) {
      for (vectors.Begin(it); it.valid; vectors.Next(it)) {
       const std::wstring& key=Graphics::MaterialParameterNames::Get()->GetName(vectors.Key(it));
       const Math::VectorUA4f& value=vectors.Value(it);
       text(text(stream,"\t<vector4f Name=\"")->ResetWideStringStream(key),"\" value=\"");
       number(stream,value.x); text(stream," "); number(stream,value.y); text(stream," ");
       number(stream,value.z); text(stream," "); number(stream,value.w); text(stream," ");
       text(stream,"\"/>\n");
      }
     }
    }
    {
     Map<unsigned,float>::Iterator it;
     it.current.owner=0; it.current.node=0;
     if (floats.Size()) {
      for (floats.Begin(it); it.valid; floats.Next(it)) {
       const std::wstring& key=Graphics::MaterialParameterNames::Get()->GetName(floats.Key(it));
       const float& value=floats.Value(it);
       text(refNumber(text(text(stream,"\t<float Name=\"")->ResetWideStringStream(key),"\" value=\""),value),"\" />\n");
      }
     }
    }
    text(stream,"</MaterialObjectParameters>\n");
   }
  }
  text(stream, "</MeshHierarchy>\n");
 }
}
} }
