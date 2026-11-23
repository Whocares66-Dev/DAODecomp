#pragma once
#define NOMINMAX
#include <xmmintrin.h>
#include <new>
#include "AtmosphereConstants.h"
#include "Math/VectorUA4f.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
struct Vector3 { float x,y,z; static void Normalized(Vector3* __restrict out, const Vector3* v); struct Zero { static unsigned s_guard; static Vector3 s_vector; }; };
struct Vec4 { float x,y,z,w; };
class Quaternion { public: float x,y,z,w; static Quaternion* Multiply(Quaternion*,const Quaternion*,const Quaternion*); static Vector3* RotateVector(Vector3*,const Quaternion*,const Vector3*); };
namespace Math { struct Vector4f {
 void* NormalizedW(float* source);
 static float* __cdecl NormalizedXYZ(float* out, float* v);
 static void* __cdecl SubHomogeneous(void* out, void* a, void* b);
 // VC8 forbids a user-declared assignment operator on union members.
 // Expose the out-of-line operator only to sources that call it.
#ifdef DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
 Vector4f& operator=(const Vector4f&);
#endif
 union { __m128 v; struct {float x,y,z,w;}; };
}; }
namespace std {
class wstring { public: int data[7]; ~wstring(); wstring operator+(const wchar_t*) const; };
template<class T> struct allocator {};
template<class T,class A=allocator<T> > class vector;
template<class T,class A> class _Vector_const_iterator {
public:
 const vector<T,A>* _Mycont; T* _Myptr;
 _Vector_const_iterator(T* p,const vector<T,A>* c) {
  if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
  _Mycont=c; _Myptr=p;
 }
 T& operator*() const { if (_Mycont == 0) _invalid_parameter_noinfo(); if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo(); return *_Myptr; }
 _Vector_const_iterator& operator+=(int n) { if (_Mycont == 0) _invalid_parameter_noinfo(); if (!(_Myptr+n <= _Mycont->last && _Myptr+n >= _Mycont->first)) _invalid_parameter_noinfo(); _Myptr+=n; return *this; }
 int operator-(const _Vector_const_iterator& b) const { return _Myptr-b._Myptr; }
};
template<class T,class A> class _Vector_iterator:public _Vector_const_iterator<T,A> {
public:
 _Vector_iterator(T* p,const vector<T,A>* c):_Vector_const_iterator<T,A>(p,c) {}
 _Vector_iterator& operator-=(int n) { return (*this += -n); }
 _Vector_iterator& operator+=(int n) { _Vector_const_iterator<T,A>::operator+=(n); return *this; }
 _Vector_iterator operator-(int n) const { _Vector_iterator tmp=*this; return tmp-=n; }
 int operator-(const _Vector_iterator& b) const { return this->_Myptr-b._Myptr; }
};
template<class T,class A> class vector {
public:
 int unk0; union {T* first;T* _Myfirst;}; union {T* last;T* _Mylast;}; union {T* capacity;T* _Myend;};
 vector(unsigned); void _Tidy() throw(); ~vector() { _Tidy(); } void resize(unsigned); void push_back(const T&);
 typedef _Vector_iterator<T,A> iterator;
 unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 bool empty() const { return size()==0; }
 iterator begin() { return iterator(first,this); } iterator end() { return iterator(last,this); }
 T& front() { return *begin(); }
 T* Begin() { return !this->empty() ? &this->front() : 0; }
 T* data() { T* p=first; unsigned n=p==0?0:last-p; if(n>0) { if(p>last) _invalid_parameter_noinfo(); if(p>=last) _invalid_parameter_noinfo(); return p; } return 0; }
 T& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
};
template<class T> struct _Tree_iterator { int pad[2]; };
template<class I,class B> struct pair { pair(); I first; B second; };
template<class T> struct list {
 int unk0; void* head; unsigned size; T defaultValue;
 struct iterator { const list* container; void* node; };
 ~list() throw(); void clear() throw(); void push_back(const T&);
};
template<class It,class Diff,class Pred> void _Sort(It,It,Diff,Pred);
template<class It,class Pred> __forceinline void sort(It first,It last,Pred pred) { _Sort(first._Myptr,last._Myptr,last-first,pred); }
}
namespace Core {
class Vector { public: template<class T> bool VectorContains(const T&); template<class T> void VectorReserveIfLarger(unsigned); template<class T> void VectorRemoveValue(T); template<class T> void ListRemoveValue(T*); };
template<class T> class ListQueue:public std::list<T> { public: ListQueue(unsigned); };
}
namespace ECBase {
template<class T> class ECDynArray:public std::vector<T> {
public:
 __forceinline ECDynArray(unsigned n):std::vector<T>(n) {}
 T* Begin() { return !this->empty() ? &this->front() : 0; }
 T* begin() { if(this->first!=0) { if(this->size()!=0) return &*std::vector<T>::begin(); } return 0; }
 T* end() { if(this->first!=0) { if(this->size()!=0) return &*(std::vector<T>::end()-1)+1; } return 0; }
 void GetVectorRange(T**,T**); static T s_default;
 T& At(unsigned i) { if(i<this->size()) return (*this)[i]; return s_default; }
 void DeleteAll(bool);
};
template<class T> class ECList:public std::list<T> {
public:
 typedef std::pair<typename std::list<T>::iterator,bool> Iterator;
 T* GetFirst(Iterator*); T* GetNext_0xC(Iterator*); bool Contains(void*);
};
}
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
namespace Graphics { class ISceneInstance;
class IAnimatable {
public:
    virtual ~IAnimatable();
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
    virtual bool vf70();
    virtual bool vf74(int n);
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int vfA4();
    virtual void SetScene(Graphics::ISceneInstance* scene);

};
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void GetMemoryFootprint(int*,int*);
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
    virtual ::IAnimatable* AsAnimatable_4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual bool vf70();
    virtual bool vf74(int n);
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void SetRoom(void*);
    virtual void vf98();
    virtual void SetFlagBits(unsigned);
    virtual void ClearFlagBits(unsigned);
    virtual unsigned int GetFlags();
    virtual void vfA8(void* scene);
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
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
};
class IRenderable { public: virtual void UpdateTransforms(int); virtual void* vf04(); virtual IAnimatable* GetAnimatable(); };
}
#include "Physics/ISimulatable.h"
namespace GraphicsStructures {
class Object:public Graphics::IAnimatable,public Graphics::IRenderable,public Graphics::IBaseObject,public Physics::ISimulatable {
public:
 __forceinline unsigned ReadFlags() { __assume(this!=0); return static_cast<Graphics::IBaseObject*>(this)->GetFlags(); }
 void InvalidateDependencies();
};
}
namespace Physics {
class PhysicsScene {
public:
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
    virtual bool vf94();
};
class PhysicsWorld { public:
virtual ~PhysicsWorld();
virtual void BeginUpdate();
virtual void UpdateScene(void*);
virtual PhysicsScene* CreateScene(int);
virtual void vfunction5(void*,void*);
virtual void vfunction6(void*,void*);
virtual void ReleaseScene(void*);
virtual void vf1C();
virtual void vf20();
virtual void vf24();
};
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual PhysicsWorld* CreateWorld();
    static PhysicsManager* Get();
};
}
namespace GraphicsStructures { class SpeedTreeWorld { public: SpeedTreeWorld(); virtual ~SpeedTreeWorld(); virtual void SetWind(void*); virtual void Update(); int pad[6]; }; }
namespace Renderer {
class EclipseUmbraScene { public:
 EclipseUmbraScene(void*); virtual ~EclipseUmbraScene();
 void SetCutoff(float,bool); void UpdateEmitters(); void RemoveObject(void*); void AddObject(Graphics::IBaseObject*); void ResolveVisibilityAndDraw(void*);
 int pad[31];
};
void* ResolveCamera(void*); void ClearAuxRenderTargets(); void CacheFrameParameters();
class ICameraInternal { public: virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual float GetFloat13C(); };
}
#include "Renderer/SubmissionQueue.h"
#include "Graphics/ISceneSubManager.h"
namespace Graphics {
class ICamera { public:
virtual ~ICamera();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void SetCutoffValue(float);
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void UnprojectScreenPoint(int x, int y, Math::Vector4f* nearPoint, Math::Vector4f* farPoint);
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual void vf60();
virtual Renderer::SubmissionQueue* GetSubmissionQueue(int);
};
}
class IRoomLayout { public: ECBase::ECDynArray<GraphicsStructures::Object*>* GetSceneObjectVector(); void NoOp(); };
namespace Graphics {
class ISceneInstance {
public:
 virtual void OnObjectAdded(IBaseObject*);
 virtual void OnObjectRemoved(void*);
 virtual void HandleObjectEvent(void*,int);
 ISceneInstance(bool); ~ISceneInstance();
 void SetCamera(void*,bool,unsigned char);
 void EnableSpeedTreeWorld(bool); void UpdateWind(); void* GetPhysicsScene(int); void CreatePhysicsScene(); void SetPhysicsSimulationEnabled(bool); bool IsPhysicsSimulationEnabled();
 void DrawScene(); void BeginEmitterUpdate(void*); void BeginAnimationUpdate(void*); void WaitEmitterUpdate(); void WaitAnimationUpdate(); void* GetManager(int); bool IsActive(); void ClearDrawFlag(); void SetFocusObject(unsigned);
 bool ObjectLacksFlag0x100(void*,void*);
 void SetObjectDetached(IBaseObject*,int); void SetCutoff(float,bool); void GetWaterFogParameters(void**,int*);
 void CopyLayoutVector4ToGlobal(); void SetPlayerPosition(const Math::Vector4f*); void GetPlayerPosition(void*); void UpdatePhysics(); void DetachAllObjects(); void FinishDraw(); void UpdateObjects(); void* GetCamera(); void UpdateSky(); void RemoveObject(void*,bool); void PrepareFrame();
 void GetSkyParameters(void**,unsigned*); void GetFogParameters(void**,unsigned*); void GetCloudParameters(void**,unsigned*);
 ECBase::ECList<GraphicsStructures::Object*>* GetObjects(); bool SubmitOverlayRenderables(ICamera*); static void Destroy(ISceneInstance*);
 void AddObject(IBaseObject*,bool); void RemoveLayoutObjects(IRoomLayout*); static ISceneInstance* Create(bool); void PlaceModelObject(IBaseObject*,void*,void*);
 struct PlayerPosition { float x,y,z,w; PlayerPosition() {
 if ((Vector3::Zero::s_guard&1)==0) { Vector3::Zero::s_guard|=1; Vector3::Zero::s_vector.x=0.0f; Vector3::Zero::s_vector.y=0.0f; Vector3::Zero::s_vector.z=0.0f; }
 x=Vector3::Zero::s_vector.x; y=Vector3::Zero::s_vector.y; z=Vector3::Zero::s_vector.z;
 } };
 static unsigned __int64 s_backgroundCategories,s_terrainCategory;
 int pad4[3]; unsigned char drawEnabled,drawOnce; char pad12[2];
 std::vector<Math::Vector4f> fogParameters;
 float waterFogParameters,unk28; int pad2c[2];
 std::vector<Math::Vector4f> skyParameters,cloudParameters;
 std::vector<ISceneSubManager*> field54;
 void* layout; void* focusObject; int pad6c;
 PlayerPosition playerPosition;
 GraphicsStructures::SpeedTreeWorld* speedTreeWorld; void* offscreenTarget; AtmosphereConstants* atmosphere; unsigned char unk8C; char pad8d[3];
 Core::ListQueue<GraphicsStructures::Object*> objects;
 std::vector<unsigned> field_0xA0;
 std::vector<GraphicsStructures::Object*> updateObjects;
 ICamera* camera; unsigned char ownsCamera; char padc5[3];
 Physics::PhysicsWorld* physicsManager; Physics::PhysicsScene* physicsScene;
 unsigned char simple; char padd1[3]; Renderer::EclipseUmbraScene* umbraScene;
 ISceneSubManager* animManager; ISceneSubManager* lightManager; ISceneSubManager* emitterManager;
 std::vector<IRenderable*> pendingObjects; int padf4[3];
};
}
