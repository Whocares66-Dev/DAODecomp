namespace std {
template<class K, class V> struct pair { K first; V second; };
template<class K, class V> class map { public: struct insertResult { int iterator[2]; bool second; }; insertResult insert(const pair<K,V>& value); };
}
class Stub { public: bool MapIntIntInsert(const int& key, const int& value); };
__declspec(noinline) bool Stub::MapIntIntInsert(const int& key, const int& value) {
 std::pair<int,int> p={key,value}; return ((std::map<int,int>*)this)->insert(p).second;
}
class CSpeedTreeRT { public: void GetGeometry(void* sdk, int kind); int GetBranchLightingMethod(); int GetBranchWindMethod(); };
namespace GraphicsStructures {
class VertexElement {
public:
 int stream, offset, type, method, usage, usageIndex;
 VertexElement();
 __forceinline int Set(int off, int format, int semantic, const int& index = 0) {
  type=format; method=semantic; usageIndex=0; offset=off; stream=0; usage=index;
  switch(format) { case 1:return 8; case 3:return 16; case 4:return 4; case 16:return 8; default:return 0; }
 }
 __forceinline int SetTexture(int off, int format, int semantic, const int& index) {
  usageIndex=0; stream=0; type=format; usage=index; method=semantic; offset=off;
  return 8;
 }
};
class SpeedTreeModel : public CSpeedTreeRT {
public:
 class KindGeometry { public: VertexElement* vertexElements; unsigned int vertexSize, vertexCount; int map[7]; unsigned char sdk[0x198]; };
 int pad0[0x1ec/4];
 KindGeometry branchGeometry, frondGeometry, leafCardGeometry, leafMeshGeometry, billboardGeometry;
 unsigned int kindMask;
 void BuildGeometry(int kind);
 void BuildLeafVertexElements(unsigned int kind);
};
// FUNCTION: 0x005339E0
void SpeedTreeModel::BuildGeometry(int kind) {
 KindGeometry* geom; unsigned char* sdk; int texCoord; VertexElement* elements; VertexElement* elem; unsigned int count; int size; int offset;
 switch((volatile int&)kind) {
 case 1:
  GetGeometry(branchGeometry.sdk,1); geom=&branchGeometry; sdk=branchGeometry.sdk; goto common;
 case 2:
  GetGeometry(frondGeometry.sdk,2); geom=&frondGeometry; sdk=frondGeometry.sdk+0x60;
 common:
  geom->vertexSize=0; count=*(unsigned int*)(sdk+0x10); offset=0; texCoord=0; geom->vertexCount=count;
  if(!count)break;
  kindMask|=(volatile int&)kind;
  elements=new VertexElement[14];
  count=0;
  if(*(int*)(sdk+0x24)) { size=elements[count].Set(offset,16,0); ++count; offset+=size; geom->vertexSize+=size; }
  if(GetBranchLightingMethod()==1) { size=elements[count].Set(offset,4,10); ++count; offset+=size; geom->vertexSize+=size; }
  else {
   if(*(int*)(sdk+0x18)) { size=elements[count].Set(offset,16,3); ++count; offset+=size; geom->vertexSize+=size; }
   if(*(int*)(sdk+0x1c)) { size=elements[count].Set(offset,16,7); ++count; offset+=size; geom->vertexSize+=size; }
   if(*(int*)(sdk+0x20)) { size=elements[count].Set(offset,16,6); ++count; offset+=size; geom->vertexSize+=size; }
  }
  if(GetBranchWindMethod()==0) { size=elements[count].Set(offset,3,5); ++count; offset+=size; geom->vertexSize+=size; texCoord=1; }
  if(*(int*)(sdk+0x40)) { size=elements[count].Set(offset,1,5,texCoord); kind=0; ((Stub*)geom->map)->MapIntIntInsert(texCoord,kind); ++texCoord; geom->vertexSize+=size; ++count; offset+=size; }
  if(*(int*)(sdk+0x48)) { size=elements[count].SetTexture(offset,1,5,texCoord); kind=2; ((Stub*)geom->map)->MapIntIntInsert(texCoord,kind); ++texCoord; geom->vertexSize+=size; ++count; offset+=size; }
  if(*(int*)(sdk+0x44)) { size=elements[count].SetTexture(offset,1,5,texCoord); kind=1; ((Stub*)geom->map)->MapIntIntInsert(texCoord,kind); ++texCoord; geom->vertexSize+=size; ++count; offset+=size; }
  elem=elements+count; size=elem->Set(offset,1,5,texCoord); kind=7; ((Stub*)geom->map)->MapIntIntInsert(texCoord,kind); geom->vertexSize+=size; elem[1].stream=-1; geom->vertexElements=elements; break;
 case 4:BuildLeafVertexElements(4); break;
 case 8:BuildLeafVertexElements(8); break;
 case 0x100:GetGeometry(billboardGeometry.sdk,8); kindMask|=0x100; break;
 }
}
}
