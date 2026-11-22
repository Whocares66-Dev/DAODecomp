// best attempt, score 18 (0 = match), sol, from a run that did not finish (error: The float slot now matches, leaving 39 bytes of register differences. Iâ€™m using the remaining checks to try source forms)
#define Vector3 Vector3Base
#include <MovementPath.h>
#undef Vector3
class Vector3 : public Vector3Base { public: static Vector4f Normalized(const Vector4f&); };
#include <CWalkHitInfo.h>
#include <math.h>
__forceinline Math::CollisionOutputParameter::~CollisionOutputParameter() {}
namespace SmartData { class Attribute { public: int Get(); }; }
class CCCreature;
class CClientExoApp { public: char pad[0x118]; struct World* world; CCCreature* GetCreatureById(unsigned int); };
struct World { char pad[0xc4]; bool moverClass; char padc5[3]; float moverSize; __forceinline void SetMoverClass(bool v) {moverClass=v;} __forceinline void SetMoverSize(float v) {moverSize=v;} };
extern CClientExoApp* g_clientExoApp;
extern float g_requestPathStepScale;
class CCArea { public: bool FanSearch(Vector4f*,Vector4f*,float,MovementPath*,Vector4f*); int NearestFree(const Vector4f*,Vector3*,float,MovementPath*,int,Vector4f*); int WalkLine(const Vector3&,const Vector3&,const float&,float,Math::CollisionOutputParameter*); };
namespace Math { struct Vector4f { float x,y,z,w; }; }
class CCObject { public:
 virtual void vf00();
 virtual void vf04();
 virtual void vf08();
 virtual void vf0C();
 virtual void vf10();
 virtual void vf14();
 virtual void vf18();
 virtual void vf1C();
 virtual void vf20();
 virtual void vf24();
 virtual void vf28();
 virtual void vf2C();
 virtual void vf30();
 virtual void vf34();
 virtual void vf38();
 virtual void vf3C();
 virtual void vf40();
 virtual void vf44();
 virtual void vf48();
 virtual void vf4C();
 virtual void vf50();
 virtual void vf54();
 virtual void vf58();
 virtual void vf5C();
 virtual void vf60();
 virtual void vf64();
 virtual void vf68();
 virtual void vf6C();
 virtual void vf70();
 virtual void vf74();
 virtual void vf78();
 virtual void vf7C();
 virtual void vf80();
 virtual void vf84();
 virtual void vf88();
 virtual void vf8C();
 virtual void vf90();
 virtual void vf94();
 virtual void vf98();
 virtual float PersonalSpace();
 SmartData::Attribute attr; char pad[0x120-8]; Math::Vector4f position; Math::Vector4f orientation; char pad140[0x2b0-0x140]; int aiLevel;
 void SetPosition(const Vector4f*,bool);
 int RequestPath(CCCreature*,const Vector4f*,const Vector4f*);
};
class CCCreature : public CCObject { public: char pad2B4[0xc90-0x2b4]; int unkC90; MovementPath* Movement(); void PlaceObstacle(); };

class NormalizeHelper { public: static Vector3* Normalized(Vector3*,const Vector3*); };
__forceinline Vector4f FromXYZ(float x,float y,float z) { Vector4f t; t.x=x; t.y=y; t.z=z; return t; }
__forceinline Vector4f Subtract(const Vector4f& a,const Vector4f& b) { Vector4f t=a; t.v=_mm_sub_ps(a.v,b.v); return t; }
__forceinline float InitScale(int& level, int value) { level=value; return 1.0f; }
// FUNCTION: 0x0073EA80
int CCObject::RequestPath(CCCreature* creature,const Vector4f* target,const Vector4f* overrideStart)
{
 int area = attr.Get();
 if (!creature) return 8;
 MovementPath* path=creature->Movement();
 if (!path) return 8;
 unsigned char found = (unsigned char&)path->found;
 if (found == 1) return found;
 World* world = g_clientExoApp->world;
 world->SetMoverClass(creature->unkC90 != 0);
 world->SetMoverSize(creature->PersonalSpace());
 Vector4f start, goal, direction;
 if ((char)path->HasPathSearch()) {
  Vector4f temp; temp.x=path->startPosition.x; temp.y=path->startPosition.y; temp.z=path->startPosition.z; start=temp;
  temp.x=path->goalPosition.x; temp.y=path->goalPosition.y; temp.z=path->goalPosition.z; goal=temp;
  temp.x=path->goalDirection.x; temp.y=path->goalDirection.y; temp.z=path->goalDirection.z; direction=temp;
 } else {
  start=*(Vector4f*)&creature->position;
  if (overrideStart) start=*overrideStart;
  goal=*target;
  direction=Vector3::Normalized(Subtract(goal,start));
  CCArea* a=(CCArea*)this;
  int currentArea=attr.Get();
  if (!path->IsFree((void*)target,currentArea,0,0)) {
   Vector4f neg=FromXYZ(-direction.x,-direction.y,-direction.z);
   a->NearestFree(target,(Vector3*)&neg,2.0f,path,0,&goal);
  }
  currentArea=attr.Get();
  if (!path->IsFree(&start,currentArea,0,0)) {
   if (a->FanSearch(&start,&direction,5.0f,path,&start)) path->startsAwayFromMover=true;
   else if (a->NearestFree(&start,(Vector3*)&direction,5.0f,path,0,&start)) creature->SetPosition(&start,false);
  }
  path->SetStart(area,start,*(Vector4f*)&creature->orientation);
  path->SetGoal(area,&goal,&direction);
 }
 path->LiftObstacle();
 CCCreature* other=g_clientExoApp->GetCreatureById(path->targetId);
 if (other) other->Movement()->LiftObstacle();
 int result;
 if (path->Direct(0,0)) {
  const Vector4f* __restrict facing=(const Vector4f*)&creature->orientation; path->Clear(); path->SetStart(area,start,*facing); path->SetGoal(area,&goal,&direction);
  path->AddWaypoint(*(Vector3*)&start); path->AddWaypoint(*(Vector3*)&goal); result=1;
 } else {
  int level;
  float scale=InitScale(level,creature->aiLevel);
  if (level>3) { double factor=(float)(level-3)+1.0; if (factor>2.0) factor=2.0; scale=(float)factor; }
  scale=g_requestPathStepScale*scale;
  result=path->Step((float)(scale*0.003000000026077032));
  if (result!=1 && result!=2 && result!=4 && result!=3 && result!=6 && result!=7 && fabs(start.z-goal.z)<=0.5f) {
   CWalkHitInfo hit; float radius=path->parameters->radius;
   bool canWalk=((CCArea*)this)->WalkLine(*(Vector3*)&start,*(Vector3*)&goal,radius,0.5f,&hit)==1;
   if (canWalk) {
    path->Clear(); path->SetStart(area,start,*(Vector4f*)&creature->orientation); path->SetGoal(area,&goal,&direction);
    path->AddWaypoint(*(Vector3*)&start); path->AddWaypoint(*(Vector3*)&goal); result=1;
   } else result=5;
  }
 }
 creature->PlaceObstacle(); unsigned targetId=path->targetId; other=g_clientExoApp->GetCreatureById(targetId); if (other) other->PlaceObstacle();
 if (result==1) path->SetFound(true,0); else if (result==5) path->SetFailed(true,0);
 return result;
}







