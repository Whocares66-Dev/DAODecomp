#pragma once
#include <string.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
struct Elem16;
struct Quad { int a,b,c,d; };
namespace ECInput {
class IRawInput { public: virtual void vf00(int); virtual void Poll(void*); virtual void GetInputState(unsigned int*, void*); };
}
namespace std {
template<class T> class list { public: int unk0; void* unk4; int unk8; Quad q; list(int) {} static void* _Buyheadnode(); ~list() throw(); };
template<class T> class vector { public:
 int unk0; T* first; T* last; T* end; static T s_default;
 vector(unsigned int) throw(); void _Tidy() throw(); ~vector() { _Tidy(); }
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
 __forceinline T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if (first == 0 || !(i < size())) return s_default; return vec_at(i); }
 void insert(void*, unsigned int);
};
}
namespace Input {
class DeviceStates : public std::list<int> { public:
 DeviceStates(); ~DeviceStates(); static void* Get();
 ECInput::IRawInput* GetRawInputDevice(); __forceinline unsigned GetRawInputDevice(int) { static int s_guard = 0; if (!(s_guard & 1)) { s_guard |= 1; s_rawInputDeviceIndex = s_nextDeviceIndex++; } return s_rawInputDeviceIndex; } void Poll(void*); void GetInputState(unsigned int*, void*); void* InitEvents(Quad); void AddRawInputDevice(); static int InitHelper(DeviceStates*);
 static int s_nextDeviceIndex; static unsigned s_rawInputDeviceIndex;
 std::vector<ECInput::IRawInput*> rawInputs;
};
}


