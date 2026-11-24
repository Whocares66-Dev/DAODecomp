#include "CScriptLocation.h"
#include "ScriptArray.h"
#include <new>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// out of line in the exe (0x005C1770, 0x0063D330)
template<> void* ECBase::ECDynArray<unsigned int>::At(unsigned int n);
template<> void std::vector<unsigned int>::resize(size_type newSize);

class Stub { public: void NoOp(); };
class CCArea;
class CCObject { public: CCArea* Area(); };
class CCArea { public: ECBase::ECDynArray<unsigned int> GetNearestObjects(CCObject*, int, int, ECBase::ECString*, int, int, int, int, int); ECBase::ECDynArray<unsigned int> GetNearestObjectsToLocation(Vector3*, int, int); };
class CClientExoApp { public: CCObject* GetObjectById(unsigned int); CCArea* GetGameObjectById(int); };
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopObject(int*); int StackPopString(ECBase::ECString*); int StackPopEngineStructure(int,int*); int StackPushArray(const ScriptArray*); };
extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_VirtualMachine;
class ClientScriptCommand { public: int GETNEARESTOBJECTBYTAG(int,int); };
// FUNCTION: 0x006DAB80
int ClientScriptCommand::GETNEARESTOBJECTBYTAG(int commandId, int argumentCount)
{
 int object = -1;
 ECBase::ECString tag;
 int type = -1;
 int filter = 0;
 ECBase::ECDynArray<unsigned int> objects;
 ECBase::ECDynArray<unsigned int> ids;
 Vector3f position;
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
  if (area) objects = area->GetNearestObjectsToLocation((Vector3*)&position,mask,count);
 }
 int size = objects.size();
 int n;
 if (size < count) {
  size = objects.size();
  n = size;
 } else {
  n = count;
 }
 ids.resize(n);
 for (int i = 0; i < n; ++i) *(unsigned int*)ids.At(i) = *(unsigned int*)objects.At(i);
 ScriptArray* result = new ScriptArray(&ids);
 if (!g_VirtualMachine->StackPushArray(result)) return -0x27e;
 if (result) delete result;
 if (location) { CScriptLocation* p = location; ((Stub*)p)->NoOp(); delete p; location = 0; }
 return 0;
}


