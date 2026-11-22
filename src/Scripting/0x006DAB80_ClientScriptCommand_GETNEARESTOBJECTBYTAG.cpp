#include "CScriptLocation.h"
#include "ScriptArray.h"
#include <new>
#include <xmmintrin.h>
namespace std {
template<> class vector<void*> { public: int unk; void** begin; void** end; void** capacity; vector(unsigned int); void _Tidy() throw(); };
template<> class vector<unsigned int> { public: int pad[4]; void resize(unsigned int); };
class wstring { public: char pad[28]; wstring(); ~wstring(); };
}
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public:
 ECDynArray(unsigned int n) : std::vector<T>(n) {}
 ~ECDynArray() { ((std::vector<void*>*)this)->_Tidy(); }
 ECDynArray& operator=(const ECDynArray&); T* At(unsigned int);
 int Size() const { const std::vector<void*>* v=(const std::vector<void*>*)this; int size; if (v->begin == 0) size = 0; else size = v->end-v->begin; return size; }
 void resize(unsigned int n) { ((std::vector<unsigned int>*)this)->resize(n); }
}; }
// Model the free helper ABI: the vector arrives in ECX and the 4-byte index on the stack.
// A trivial aggregate index is stack-passed under VC8 __fastcall.
namespace Core { struct VectorIndex { unsigned int value; }; template<class T> T* __fastcall VectorAt(ECBase::ECDynArray<T>*, VectorIndex); }
class Stub { public: void NoOp(); };
class CCArea;
class CCObject { public: CCArea* Area(); };
class CCArea { public: ECBase::ECDynArray<void*> GetNearestObjects(CCObject*, int, int, std::wstring*, int, int, int, int, int); ECBase::ECDynArray<void*> GetNearestObjectsToLocation(Vector3*, int, int); };
class CClientExoApp { public: CCObject* GetObjectById(unsigned int); CCArea* GetGameObjectById(int); };
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopObject(int*); int StackPopString(std::wstring*); int StackPopEngineStructure(int,int*); int StackPushArray(int*); };
extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_VirtualMachine;
__forceinline int ClampCount(int count, int size, const ECBase::ECDynArray<void*>& objects) { int result; if (size < count) result = objects.Size(); else result = count; return result; }
class ClientScriptCommand { public: int GETNEARESTOBJECTBYTAG(int,int); };
// FUNCTION: 0x006DAB80
int ClientScriptCommand::GETNEARESTOBJECTBYTAG(int commandId, int argumentCount)
{
 int object = -1;
 std::wstring tag;
 int type = -1;
 int filter = 0;
 ECBase::ECDynArray<void*> objects(0);
 ECBase::ECDynArray<int> ids(0);
 __declspec(align(16)) Vector3 position;
 CScriptLocation* location = 0;
 if (commandId == 0x96 || commandId == 0x95 || commandId == 0x97 || commandId == 0x98) {
  if (!g_VirtualMachine->StackPopObject(&object)) return -0x27f;
 } else if (commandId == 0x99) {
  location = new CScriptLocation;
  if (!g_VirtualMachine->StackPopEngineStructure(1,(int*)&location)) return -0x27f;
 }
 if (commandId == 0x95) { if (!g_VirtualMachine->StackPopString(&tag)) return -0x27f; }
 else if (commandId == 0x97) { if (!g_VirtualMachine->StackPopInteger(&type)) return -0x27f; }
 else if (commandId == 0x98) { if (!g_VirtualMachine->StackPopInteger(&filter)) return -0x27f; }
 int mask;
 int count;
 if (!g_VirtualMachine->StackPopInteger(&mask)) return -0x27f;
 if (!g_VirtualMachine->StackPopInteger(&count)) return -0x27f;
 if (count <= 0) count = 1;
 if (commandId == 0x96 || commandId == 0x95 || commandId == 0x97 || commandId == 0x98) {
  int a = 0;
  if (!g_VirtualMachine->StackPopInteger(&a)) return -0x27f;
  int b = 0;
  if (!g_VirtualMachine->StackPopInteger(&b)) return -0x27f;
  int c = 0;
  if ((commandId == 0x96 && argumentCount > 5) || argumentCount > 6)
   if (!g_VirtualMachine->StackPopInteger(&c)) return -0x27f;
  CCObject* obj = g_clientExoApp->GetObjectById(object);
  if (obj) { CCArea* area = obj->Area(); if (area) objects = area->GetNearestObjects(obj,mask,count,&tag,type,filter,a,b,c); }
 } else if (commandId == 0x99) {
  CClientExoApp* app = g_clientExoApp;
  __declspec(align(16)) struct { float x,y,z,w; } tmp;
  tmp.x = location->position.x; tmp.y = location->position.y; tmp.z = location->position.z;
  _mm_store_ps(&position.x, _mm_load_ps(&tmp.x));
  int areaId = location->area;
  CCArea* area = app->GetGameObjectById(areaId);
  if (area) objects = area->GetNearestObjectsToLocation(&position,mask,count);
 }
 int n = ClampCount(count, objects.Size(), objects);
 ids.resize(n);
 for (int i = 0; i < n; ++i) *Core::VectorAt(&ids,*(Core::VectorIndex*)&i) = (int)*Core::VectorAt(&objects,*(Core::VectorIndex*)&i);
 ScriptArray* result = new ScriptArray((std::vector<int>*)&ids);
 if (!g_VirtualMachine->StackPushArray((int*)result)) return -0x27e;
 if (result) delete result;
 if (location) { CScriptLocation* p = location; ((Stub*)p)->NoOp(); delete p; location = 0; }
 return 0;
}


