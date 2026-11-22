#include <xmmintrin.h>
struct Vector3 { float x,y,z; };
struct Vec4 { float x,y,z,w; };
class Quaternion { public: float x,y,z,w; static Quaternion* Multiply(Quaternion*,const Quaternion*,const Quaternion*); static Vector3* RotateVector(Vector3*,const Quaternion*,const Vector3*); };
#include <xmmintrin.h>
namespace std { class wstring { public: int data[7]; ~wstring(); wstring operator+(const wchar_t*) const; }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: T* target; void* unk4; SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); } void CopyFrom(const SynchSafePointer&); ~SynchSafePointer() { Release(); } void Release(); }; }
namespace Animation { class AnimationManager { public:
virtual void vf00();
virtual void vf01();
virtual void vf02();
virtual void vf03();
virtual void vf04();
virtual void vf05();
virtual void vf06();
virtual Multithreading::SynchSafePointer<int> GetTree(const std::wstring&); static AnimationManager* Get(); }; }
class IAnimatable { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual bool SetTree(Multithreading::SynchSafePointer<int>);
virtual void vf1C();
virtual bool vf20(const std::wstring&, void*, float, float);
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48(const std::wstring&, void*, float, float);
};
namespace Graphics { class IBaseObject { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void SetPlaceTeleport(Vec4*);
virtual void SetOrientation(const Quaternion&);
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
virtual IAnimatable* AsAnimatable_4C();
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
virtual void SetRoom(void*);
virtual void vf98();
virtual void vf9C();
virtual void vfA0();
virtual void vfA4();
virtual void vfA8();
virtual void SetUniformScale(float);
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void vfCC();
virtual void vfD0();
virtual void vfD4();
virtual void vfD8();
virtual void vfDC();
virtual void vfE0();
virtual void vfE4();
virtual void vfE8();
virtual void vfEC();
virtual void vfF0();
virtual void vfF4();
virtual void vfF8();
virtual void BakeStatic();
virtual void vf100();
virtual void vf104();
virtual void vf108();
virtual void vf10C();
virtual void vf110();
virtual void vf114();
virtual void vf118();
virtual void vf11C();
virtual void vf120();
virtual void vf124();
virtual void vf128();
virtual void vf12C();
virtual void vf130();
virtual void vf134();
virtual void SetUserParametersOnNodes(void*);
virtual void vf13C();
virtual void vf140();
virtual void vf144();
virtual void SetEnvModelCutAwayOverride(bool);
}; class ISceneInstance { public: bool ObjectLacksFlag0x100(void*,void*); void AddObject(IBaseObject*,bool); void PlaceModelObject(IBaseObject*,void*,void*); }; }
// FUNCTION: 0x0053A510
void Graphics::ISceneInstance::PlaceModelObject(IBaseObject* object, void* parent, void* placement) {
 float* p=(float*)parent; float* q=(float*)placement;
 __declspec(align(16)) Vec4 pos; pos.x=p[8]; pos.y=p[9]; pos.z=p[10];
 Quaternion rot; rot.x=p[12]; rot.y=p[13]; rot.z=p[14]; rot.w=p[15];
 __declspec(align(16)) Vector3 rv;
 Vector3* r=Quaternion::RotateVector(&rv,&rot,(Vector3*)placement);
 *(__m128*)&pos = _mm_add_ps(*(__m128*)r,*(__m128*)&pos);
 __declspec(align(16)) Vec4 dest; dest.x=pos.x; dest.y=pos.y; dest.z=pos.z; dest.w=1.0f;
 object->SetPlaceTeleport(&dest);
 object->SetOrientation(*Quaternion::Multiply((Quaternion*)&rv,&rot,(Quaternion*)(q+4)));
 if (q[8]>0.0f) object->SetUniformScale(q[8]);
 bool lacks=ObjectLacksFlag0x100(object,placement); bool has=*(int*)(q+14)!=0;
 if (lacks && !has) object->BakeStatic();
 else if (has) {
 Animation::AnimationManager* mgr=Animation::AnimationManager::Get();
 Multithreading::SynchSafePointer<int> tree=mgr->GetTree(*(std::wstring*)(q+16)+L".anb");
 if (tree.target && object->AsAnimatable_4C()->SetTree(tree) && object->AsAnimatable_4C()->vf20(*(std::wstring*)(q+16),q+9,1.0f,0.0f)) object->AsAnimatable_4C()->vf48(*(std::wstring*)(q+16),q+9,1.0f,-1.0f);
 }
 unsigned char mode=*((unsigned char*)placement+0x13c);
 if (mode==1) object->SetEnvModelCutAwayOverride(false); else if(mode==2) object->SetEnvModelCutAwayOverride(true);
 object->SetUserParametersOnNodes((char*)placement+0x5c); object->SetRoom(parent); AddObject(object,true);
}
