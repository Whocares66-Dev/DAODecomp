// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <xmmintrin.h>
#include "CGameObject.h"
#include "ScriptArray.h"  // verified class header (tools/adopt.py)
// This header carries a separate minimal vector declaration.
#define std EffectsStd
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#undef std
struct Vec4f { float x,y,z,w; };
class CCObject : public CGameObject { public:
 virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void f90(); virtual void f94(); virtual void f98(); virtual float PersonalSpace();
 char pad18[0x58]; char fx[4]; char pad74[0xac]; Vec4f position; int ForScript_IsDead();
};
namespace std { template<> class vector<unsigned int> { public: vector(void*); vector(unsigned int); ~vector() { _Tidy(); } void _Tidy(); unsigned int size(); int pad[4]; }; }
class Core { public: template<class T> T* VectorAt(unsigned int); };
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(void*); void RemoveAt(unsigned int); void* At(unsigned int); }; }
struct Location { float x,y,z,w; float dx,dy,dz,dw; unsigned int area; ~Location(); };
class CCArea { public: char pad[0x690]; std::vector<unsigned int> objects; };
class CClientExoApp { public: CCArea* GetAreaById(unsigned int); CCObject* GetObjectById(unsigned int); };
class CVirtualMachine { public: int StackPopArray(ScriptArray**); int StackPopInteger(int*); int StackPopFloat(float*); int StackPopEngineStructure(int, Location**); int StackPushArray(int*); };
extern CVirtualMachine* g_pVirtualMachine; extern CClientExoApp* g_clientExoApp;
namespace Geometry { char WithinRadius2D(const Vec4f*,float,const Vec4f*,float); char InCone2D(const Vec4f*,float,const Vec4f*,const Vec4f*,float,float); }
class ScriptCommand { public: int FilterOrGetObjectsInShape(int,int); };
// FUNCTION: 0x00670EB0
int ScriptCommand::FilterOrGetObjectsInShape(int command, int argc) {
 ScriptArray* input=0;
 if (command==0xc5 && !g_pVirtualMachine->StackPopArray(&input)) return -639;
 int mask=0x80000000; if (!g_pVirtualMachine->StackPopInteger(&mask)) return -639;
 int shape=0x80000000; if (!g_pVirtualMachine->StackPopInteger(&shape)) return -639;
 Location* loc=0; if (!g_pVirtualMachine->StackPopEngineStructure(1,&loc)) return -639;
 float radius=65505.0f, angle, length;
 if (!g_pVirtualMachine->StackPopFloat(&length)) return -639;
 if (!g_pVirtualMachine->StackPopFloat(&angle)) return -639;
 if (!g_pVirtualMachine->StackPopFloat(&radius)) return -639;
 int alive=0; if ((command==0x2a1 && argc>6) || (command==0xc5 && argc>7)) if (!g_pVirtualMachine->StackPopInteger(&alive)) return -639;
 std::vector<unsigned int>* objects=0;
 if (input) objects=new ECBase::ECDynArray<unsigned int>(input->GetObjectVector());
 else if (loc) { unsigned int areaId=loc->area; CCArea* area=g_clientExoApp->GetAreaById(areaId); if (area) objects=new ECBase::ECDynArray<unsigned int>((void*)&area->objects); }
 if (objects) {
 unsigned int index=0;
 if (objects->size() > index) do {
 CClientExoApp* app=g_clientExoApp;
 CCObject* obj=app->GetObjectById(*((Core*)objects)->VectorAt<unsigned int>(index));
 char keep=0;
 if (obj && (unsigned char)((SEffectsHolder*)obj->fx)->IsActive() && obj->IsOfTypeMask(mask) && (!alive || !obj->ForScript_IsDead())) {
 switch (shape) { case 2: { __declspec(align(16)) Vec4f d,p; d.x=loc->dx; d.y=loc->dy; d.z=loc->dz; p.x=loc->x; p.y=loc->y; p.z=loc->z; keep=Geometry::InCone2D(&obj->position,obj->PersonalSpace(),&p,&d,length,angle); break; }
 case 1: { __declspec(align(16)) Vec4f p; p.x=loc->x; p.y=loc->y; p.z=loc->z; keep=Geometry::WithinRadius2D(&obj->position,obj->PersonalSpace(),&p,length); break; }
 
 }
 }
 if (keep) ++index; else ((ECBase::ECDynArray<unsigned int>*)objects)->RemoveAt(index);
 } while (index<objects->size());
 } else objects=new std::vector<unsigned int>((unsigned int)0);
 ScriptArray result(objects);
 if (!g_pVirtualMachine->StackPushArray(&result.tag)) return -638;
 if (input) { delete input; input=0; } if (loc) { delete loc; loc=0; } delete objects;
 return 0;
}




