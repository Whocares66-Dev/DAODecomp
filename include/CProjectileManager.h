#pragma once
extern "C" int __cdecl rand();
void _invalid_parameter_noinfo();
namespace std {
struct _Tree_iterator_stub { int unk0, unk4; };
template<class T> struct _Tree_iterator { int unk0, unk4; };
template<class K, class V> struct pair { K first; V second; pair(); };
template<class T> class list { public: int unk0, unk4, unk8, unkC; ~list() throw(); __declspec(noalias) void push_back(const T&); };
template<class T> class vector;
template<class T> struct _Vector_iterator { vector<T>* container; T* pointer; _Vector_iterator(T*, vector<T>*); };
template<class T> class vector { public:
 int unk0; T* begin; T* end; T* capacityEnd;
 vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); }
 __declspec(noalias) bool VectorContains(const T*);
 void push_back(T*); __declspec(noalias) void push_back(const T&);
 _Vector_iterator<T> insert(_Vector_iterator<T>, const T&);
 unsigned int size() const { return begin == 0 ? 0 : end - begin; }
 unsigned int capacity() const { return begin == 0 ? 0 : capacityEnd - begin; }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(begin + i); }
};
}
namespace Core { class PointerArray { public: unsigned int* data; unsigned int count; ~PointerArray() throw(); }; }
template<class T> class FixedArray : public Core::PointerArray { public:
 static unsigned int s_default; FixedArray(unsigned int); ~FixedArray() {} void Resize(unsigned int);
};
namespace ECBase {
template<class T> class ECList : public std::list<T> { public:
 T* GetNext_0xC(std::pair<std::_Tree_iterator_stub, unsigned char>*);
 T* ListFrontOrDefault(std::pair<std::_Tree_iterator_stub, unsigned char>*);
 T* GetNext_0xC(std::pair<std::_Tree_iterator<unsigned int>, bool>*);
 T* ListFrontOrDefault(std::pair<std::_Tree_iterator<unsigned int>, bool>*);
 unsigned int GetDword_0x8(); bool Contains(void*);
};
}
namespace Core { template<class T> class ListQueue : public ECBase::ECList<T> { public:
 ListQueue(unsigned int); ~ListQueue() throw() {} __declspec(noalias) void ListRemoveValue(const T*);
}; }
namespace SmartData { template<class T> class Attribute { public: int unk0[4]; T Get(); }; }
class CCArea;
class CProjectile { public:
 virtual ~CProjectile();
 virtual void vf001();
 virtual void vf002();
 virtual void vf003();
 virtual void vf004();
 virtual void vf005();
 virtual void vf006();
 virtual void vf007();
 virtual void vf008();
 virtual void vf009();
 virtual void vf010();
 virtual void vf011();
 virtual void vf012();
 virtual void vf013();
 virtual void vf014();
 virtual void vf015();
 virtual void vf016();
 virtual void vf017();
 virtual void vf018();
 virtual void vf019();
 virtual void vf020();
 virtual void vf021();
 virtual void vf022();
 virtual void vf023();
 virtual void vf024();
 virtual void vf025();
 virtual void vf026();
 virtual void vf027();
 virtual void vf028();
 virtual void vf029();
 virtual void vf030();
 virtual void vf031();
 virtual void vf032();
 virtual void vf033();
 virtual void vf034();
 virtual void vf035();
 virtual void vf036();
 virtual void vf037();
 virtual void vf038();
 virtual void vf039();
 virtual void vf040();
 virtual void vf041();
 virtual void vf042();
 virtual void vf043();
 virtual void vf044();
 virtual void vf045();
 virtual void vf046();
 virtual void vf047();
 virtual void vf048();
 virtual void vf049();
 virtual void vf050();
 virtual void vf051();
 virtual void vf052();
 virtual void vf053();
 virtual void vf054();
 virtual void vf055();
 virtual void vf056();
 virtual void vf057();
 virtual void vf058();
 virtual void vf059();
 virtual void vf060();
 virtual void vf061();
 virtual void vf062();
 virtual void vf063();
 virtual void vf064();
 virtual void vf065();
 virtual void vf066();
 virtual void vf067();
 virtual void vf068();
 virtual void vf069();
 virtual void vf070();
 virtual void vf071();
 virtual void vf072();
 virtual void vf073();
 virtual void vf074();
 virtual void vf075();
 virtual void vf076();
 virtual void vf077();
 virtual void vf078();
 virtual void vf079();
 virtual void vf080();
 virtual void vf081();
 virtual void vf082();
 virtual void vf083();
 virtual void vf084();
 virtual void vf085();
 virtual void vf086();
 virtual void vf087();
 virtual void vf088();
 virtual void vf089();
 virtual void vf090();
 virtual void vf091();
 virtual void vf092();
 virtual void vf093();
 virtual void vf094();
 virtual void vf095();
 virtual void vf096();
 virtual void vf097();
 virtual void vf098();
 virtual void vf099();
 virtual void vf100();
 virtual void vf101();
 virtual void vf102();
 virtual void vf103();
 virtual void vf104();
 virtual void vf105();
 virtual void vf106();
 virtual void vf107();
 virtual void vf108();
 virtual void vf109();
 virtual void vf110();
 virtual void vf111();
 virtual void vf112();
 virtual void Update(float);
 SmartData::Attribute<unsigned int> objectId;
 char pad14[0x440-0x14];
 char pad440; unsigned char flag441; char pad442[2]; int state;
 char pad448[0x4a4-0x448]; unsigned int projectileRow; unsigned int pickTarget;
 char pad4ac[0x4b8-0x4ac]; unsigned char flag4b8; char pad4b9[0x4c0-0x4b9]; int field4c0;
 void Start(void*); void* GetAttackRecord(); void* GetRecordHolder(); void LoadModel();
};
class CClientExoApp { public: CProjectile* GetProjectileById(unsigned int); int GetGameMode(); };
extern CClientExoApp* g_clientExoApp;
namespace Multithreading { class Task { public: Task(int); virtual ~Task(); virtual int RunInline(); virtual int Execute(float)=0; virtual void RemoveFromQueue(); virtual int GetStageCount(); int unk04[5]; }; unsigned int GetCurrentThreadId(); class ThreadManager { public: static ThreadManager* Get(); bool QueueTask(Task*,Task*); }; }
class ProjectileLoadTask : public Multithreading::Task { public: ProjectileLoadTask(CProjectile*, CCArea*); virtual int Execute(float); CProjectile* projectile; CCArea* area; };
class TwoDimArrayCache { public: void* AddReference(unsigned int); };
extern TwoDimArrayCache g_projectileCache;
extern unsigned int g_graphicsThreadId;
class CProjectileManager { public:
 CProjectileManager(); virtual void RemoveProjectile(unsigned int); virtual void RemoveAllProjectiles(); virtual ~CProjectileManager(); virtual void Update(float);
 FixedArray<unsigned int> hitHooks, missHooks, result4Hooks;
 Core::ListQueue<unsigned int> active; std::vector<unsigned int> loading;
 unsigned int PickTargetHook(int); void InitTargetHookTables(); void RemoveProjectilesStuckInTarget(unsigned int); void StartProjectile(void*,void*); void AddProjectile(CProjectile*,CCArea*);
};
