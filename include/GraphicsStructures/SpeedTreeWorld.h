#pragma once
#include <windows.h>
struct Vec4;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class IWindWorld {
public:
 virtual ~IWindWorld() {}
 virtual void SetWind(void*) = 0;
 virtual void Update() = 0;
 virtual void* CreateWindProxy(void*) = 0;
 virtual void DestroyWindProxy(void*) = 0;
};
class IWindProxy {
public:
 virtual ~IWindProxy();
 virtual void SetPosition(void*) = 0;
 virtual void vf08() = 0;
};
}
class IWindWorld {
public:
 virtual void vf00();
 virtual unsigned vf04();
 virtual void* vf08(unsigned);
 virtual void vf0C(float, Vec4*, int, int);
};
namespace Core { class Vector { public: template<class T> void VectorRemoveValue(T const&); }; }
namespace ECBase {
template<class T> class ECDynArray {
public:
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
 T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
 T* At(unsigned int index) { if (index < size()) return &(*this)[index]; return &s_default; }
 void DeleteAll(bool);
 T* first; T* last; static T s_default;
};
}
namespace GraphicsStructures { class SpeedTreeWorld; }
namespace std {
template<class T> struct vector : Core::Vector {
 vector(int);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 void push_back(const T&);
 unsigned int size() const { return array.size(); }
 GraphicsStructures::SpeedTreeWorld* unused();
 int allocator; ECBase::ECDynArray<void*> array; int capacity;
};
}
namespace GraphicsStructures {
class SpeedTreeWorld : public Graphics::IWindWorld {
public:
 class WindProxy : public Graphics::IWindProxy {
 public:
  WindProxy(void*, void*);
  virtual ~WindProxy() {}
  virtual void SetPosition(void*);
  virtual void vf08();
  void UpdateWind();
  SpeedTreeWorld* world; void* wind; int unk0C; float position[4]; float fraction; int unk24[3];
 };
 SpeedTreeWorld();
 virtual ~SpeedTreeWorld();
 virtual void SetWind(void*);
 virtual void Update();
 virtual void* CreateWindProxy(void*);
 virtual void DestroyWindProxy(void*);
 void DestroyWindProxy(WindProxy*);
 void* GetWindByFraction(void*, float);
 void UpdateWindProxies();
 union { ::IWindWorld* windWorld; void* unk4; };
 float unk8;
 std::vector<unsigned int> windProxies;
};
}


