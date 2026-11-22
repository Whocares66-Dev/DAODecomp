#include <new>
#include <intrin.h>
#include "Gff4/TemplateView.h"
#pragma intrinsic(_ReadBarrier)
// StructReader.h currently redeclares TemplateView and omits the wstring
// operations used here, so retain its proven layouts with the needed signatures.
namespace std {
struct wstring { int pad[7]; wstring(); ~wstring(); wstring& operator=(const wstring&); };
template<class T> struct vector {
 void* alloc; T* first; T* last; T* end;
 __declspec(noalias) void push_back(const T&);
 __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
};
}
namespace Gff4 {
struct StructReader {
 int pad[4];
 std::wstring ReadWStringById(unsigned, const std::wstring&);
 __declspec(noalias) void GetListPtrById(void*, unsigned);
 TemplateView GetTemplateView();
 unsigned ReadDword(void*, unsigned*);
 unsigned char ReadByte(void*, unsigned char*);
};
struct GenericRef {
 int a,b,c,d;
 __forceinline GenericRef(int x,int y,int z,int w) { a=x; b=y; c=z; d=w; }
 void GetStructReader(StructReader*);
};
}
class ObjectNode;
namespace Multithreading {
template<class T> struct SynchSafePointer {
 T* target; unsigned char weak;
 void CopyFrom(const SynchSafePointer&);
 __forceinline SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); }
};
}
class GraphicsStructures {
public:
 __declspec(align(16)) struct ObjectNodeBlueprint {
  virtual ~ObjectNodeBlueprint();
  char pad4[0xbc]; std::wstring name; std::wstring name2;
  std::vector<ObjectNodeBlueprint*> children;
  unsigned char soundMaterial; char pad109[0x27];
  ObjectNodeBlueprint();
 };
 struct ObjectNodeBoneBlueprint : ObjectNodeBlueprint {
  unsigned bone;
  ObjectNodeBoneBlueprint() : bone(~0u) {}
 };
 char pad0[0x10]; std::vector<unsigned> stack; char pad20[4]; Multithreading::SynchSafePointer<ObjectNode> nodePtr;
 ObjectNodeBoneBlueprint* ReadBoneBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadEmitterGroupBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadEmitterTargetBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadMeshBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadTerrainBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadWeapontrailBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadSnaptoPointBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadLightProbeBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadUsePointBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadAmbientLightBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadClothBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadPointLightBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadCrustBlueprint(Gff4::StructReader*);
 ObjectNodeBlueprint* ReadEmitterBlueprint(Gff4::StructReader*);
 bool ReadNodeRotation(Gff4::StructReader*,ObjectNodeBlueprint*);
 bool ReadNodeTranslation(Gff4::StructReader*,ObjectNodeBlueprint*);
 bool ReadExport(Gff4::StructReader*,ObjectNodeBlueprint*);
 bool ReadNodeBoundingBox(Gff4::StructReader*, Multithreading::SynchSafePointer<ObjectNode>);
};
struct Entry { unsigned short type; unsigned short pad; int offset; };
struct List { unsigned* data; int a,b; };
// FUNCTION: 0x00595610
GraphicsStructures::ObjectNodeBoneBlueprint* GraphicsStructures::ReadBoneBlueprint(Gff4::StructReader* reader) {
 std::vector<unsigned>* path; { unsigned tag=1; path=&stack; path->push_back(tag); }
 ObjectNodeBoneBlueprint* node = new ObjectNodeBoneBlueprint;
 if (!node) return 0;
 node->name = reader->ReadWStringById(6000, std::wstring());
 Gff4::TemplateView view;
 if (reader->GetTemplateView().FindFieldById(0x18ba)) {
  unsigned char zero=0;
  void* field=reader->GetTemplateView().FindFieldById(0x18ba);
  node->soundMaterial=reader->ReadByte(field, &zero);
 }
 {
 unsigned def=0;
 void* field=reader->GetTemplateView().FindFieldById(0x186e);
 node->bone=reader->ReadDword(field, &def);
 }
 ObjectNodeBlueprint* child=0;
 List list; reader->GetListPtrById(&list,6999);
 unsigned count=list.data ? *list.data : 0;
 for(unsigned i=0;i<count;++i) {
  Entry* entry=(Entry*)(list.data+1)+i;
  int dataOffset=entry->offset; _ReadBarrier();
  Gff4::StructReader sub;
  Gff4::GenericRef(list.a,list.b,dataOffset,entry->type).GetStructReader(&sub);
  unsigned label=sub.GetTemplateView().GetLabel();
  switch(label) {
  case 0x65646f6e: child=ReadBoneBlueprint(&sub); break;
  case 0x61746f72: ReadNodeRotation(&sub,node); break;
  case 0x676d656e: child=ReadEmitterGroupBlueprint(&sub); break;
  case 0x67746d65: child=ReadEmitterTargetBlueprint(&sub); break;
  case 0x6868736d: child=ReadMeshBlueprint(&sub); break;
  case 0x6e72746e: child=ReadTerrainBlueprint(&sub); break;
  case 0x6c737274: ReadNodeTranslation(&sub,node); break;
  case 0x6c727477: child=ReadWeapontrailBlueprint(&sub); break;
  case 0x70616e73: child=ReadSnaptoPointBlueprint(&sub); break;
  case 0x72706c6e: child=ReadLightProbeBlueprint(&sub); break;
  case 0x70727375: child=ReadUsePointBlueprint(&sub); break;
  case 0x746c616e: child=ReadAmbientLightBlueprint(&sub); break;
  case 0x746c636e: child=ReadClothBlueprint(&sub); break;
  case 0x746c706e: child=ReadPointLightBlueprint(&sub); break;
  case 0x74737263: child=ReadCrustBlueprint(&sub); break;
  case 0x74727078: ReadExport(&sub,node); break;
  case 0x746d656e: child=ReadEmitterBlueprint(&sub); break;
  case 0x786f6262: ReadNodeBoundingBox(&sub,nodePtr); break;
  }
  if(child) { node->children.push_back(child); child=0; }
 }
 if(path->size() > 0) --path->last;
 return node;
}

