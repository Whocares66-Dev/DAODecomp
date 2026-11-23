#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "EclipsePrivate/CContentBank_FMOD.h"
#define DAO_ECSTRING_NATIVE_STL
#include "ECBase/ECString.h"
#undef DAO_ECSTRING_NATIVE_STL

// VC8 LTCG passes the input string in ecx and the result buffer on the stack.
template<> std::wstring std::operator+(const std::wstring&, const wchar_t*);
// VC8 fastcall passes this one-word aggregate on the stack.
struct StringResultBuffer { void* address; };
extern "C" std::string* __fastcall FUN_004C3AE0(const std::wstring& source, StringResultBuffer result);

namespace {
// A VC8 single-inheritance member pointer carries the entry address. This
// gives the returned-by-value string the same call ABI as the linked code.
template<class Method, class Function>
inline Method stringMethod(Function entry) {
    union { Function address; Method method; } op;
    op.address = entry;
    return op.method;
}

// Named conversion results are constructed directly in their final storage.
class NarrowString {
public:
    explicit NarrowString(const std::wstring& source) {
        StringResultBuffer result = { storage };
        FUN_004C3AE0(source, result);
    }
    ~NarrowString() { get().~basic_string(); }
    const char* c_str() const { return get().c_str(); }

private:
    NarrowString(const NarrowString&);
    NarrowString& operator=(const NarrowString&);

    const std::string& get() const { return *reinterpret_cast<const std::string*>(storage); }
    __declspec(align(4)) char storage[sizeof(std::string)];
};
}

struct FmodEvent; struct Event;
namespace FMOD { struct EventGroup; }
struct HandleVtbl {
 void (__stdcall *Release)(Handle*);
 void* slot1;
 union { int (__stdcall* slot2)(Handle*, const char*, int, Event**); int (__stdcall *getGroup)(Handle*, const char*, bool, FMOD::EventGroup**); };
 int (__stdcall *GetEventAt)(Handle*, int, int, FmodEvent**);
 int (__stdcall *GetEventCount)(Handle*, int*);
 void* slots5to11[7];
 int (__stdcall *GetMemoryInfo)(Handle*, int, int, unsigned*, int);
};
struct Handle { HandleVtbl* vtbl; };
struct FmodEventVtbl { void* slot0; int (__stdcall *SetMode)(FmodEvent*, unsigned, int); };
struct FmodEvent { FmodEventVtbl* vtbl; };

struct FmodEventSystem;
struct FmodEventSystemVtbl { void* slots[9]; int (__stdcall *GetEvent)(FmodEventSystem*, const char*, int, void*); };
struct FmodEventSystem { FmodEventSystemVtbl* vtbl; };
extern FmodEventSystem* g_fmodEventSystem;
struct EventVtbl { void* slot0; int (__stdcall* slot1)(Event*, void*, int); };
struct Event { EventVtbl* vtbl; };
namespace FMOD { struct EventGroupVtbl { void* slots[11]; int (__stdcall *getProperty)(EventGroup*, const char*, void*); }; struct EventGroup { EventGroupVtbl* vtbl; }; }

// From src/Audio/0x005BF950_EclipsePrivate_CContentBank_FMOD_Unload.cpp
// FUNCTION: 0x005BF950
void EclipsePrivate::CContentBank_FMOD::Unload()
{
    if (handle) {
        handle->vtbl->Release(handle);
        handle = 0;
    }
}

// From src/Audio/0x005BF970_EclipsePrivate_CContentBank_FMOD_GetMemoryUsedKB.cpp
// FUNCTION: 0x005BF970
unsigned int EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB()
{
    if (handle) {
        unsigned int bytes = 0;
        if (handle->vtbl->GetMemoryInfo(handle, -1, -1, &bytes, 0) == 0) {
            return bytes >> 10;
        }
    }
    return 0xffffffff;
}

// From src/Audio/0x005C0940_EclipsePrivate_CContentBank_FMOD_CContentBank_FMOD.cpp
// FUNCTION: 0x005C0940
EclipsePrivate::CContentBank_FMOD::~CContentBank_FMOD()
{
    Unload();
}

// From src/Audio/0x005C1240_EclipsePrivate_CContentBank_FMOD_Precache.cpp
// FUNCTION: 0x005C1240
bool EclipsePrivate::CContentBank_FMOD::Precache(bool param_1)
{
    if (handle == 0) {
        return false;
    }
    int count;
    if (handle->vtbl->GetEventCount(handle, &count) != 0) {
        return false;
    }
    int i = 0;
    while (i < count) {
        FmodEvent* ev;
        if (handle->vtbl->GetEventAt(handle, i, 0, &ev) == 0) {
            if ((param_1 ? ev->vtbl->SetMode(ev, 2, 0) : ev->vtbl->SetMode(ev, 0, 0)) == 0) {
                ++i;
                continue;
            }
            std::wstring msg;
            ECBase::ECString::Format(&msg, (unsigned short*)L" Failed to precache fmod project %s", name.c_str());
            return false;
        }
        {
            std::wstring msg;
            ECBase::ECString::Format(&msg, (unsigned short*)L" Failed to precache fmod project %s", name.c_str());
            return false;
        }
    }
    return true;
}

// From src/Audio/0x005C2050_EclipsePrivate_CContentBank_FMOD_Load.cpp
// FUNCTION: 0x005C2050
bool EclipsePrivate::CContentBank_FMOD::Load()
{
    FmodEventSystem* fm = g_fmodEventSystem;
    if (fm == 0) {
        _ReadWriteBarrier();
        return false;
    }
    int hr;
    {
        typedef std::wstring (__cdecl *ConcatEntry)(const std::wstring&, const wchar_t*);
        typedef std::wstring (std::wstring::*Concat)(const wchar_t*) const;
        typedef std::string (std::wstring::*Narrow)() const;
        const Concat append = stringMethod<Concat, ConcatEntry>(&std::operator+);
        const Narrow narrow = stringMethod<Narrow>(&FUN_004C3AE0);

        std::wstring path;
        path = (name.*append)(L".fev");
        hr = fm->vtbl->GetEvent(fm, (path.*narrow)().c_str(), 0, &handle);
    }
    if (hr != 0) { _ReadWriteBarrier(); return false; }
    return true;
}

// From src/Audio/0x005C2160_EclipsePrivate_CContentBank_FMOD_PrecacheGroup.cpp
// FUNCTION: 0x005C2160
bool EclipsePrivate::CContentBank_FMOD::PrecacheGroup(void* param_1, bool param_2)
{
    if (handle == 0) {
        return false;
    }
    NarrowString buf(*static_cast<const std::wstring*>(param_1));
    Event* ev;
    int r = handle->vtbl->slot2(handle, buf.c_str(), 0, &ev);
    if (r == 0) {
        int rr;
        if (param_2) rr = ev->vtbl->slot1(ev, (void*)2, 0);
        else rr = ev->vtbl->slot1(ev, (void*)0, 0);
        if (rr == 0) {
            return true;
        }
        std::wstring tmp;
        ECBase::ECString::Format(&tmp, (unsigned short*)L" Failed to precache event group from fmod project %s", name.c_str());
    }
    return false;
}

// From src/Audio/0x005C2290_EclipsePrivate_CContentBank_FMOD_GetGroupProperty.cpp
// FUNCTION: 0x005C2290
bool EclipsePrivate::CContentBank_FMOD::GetGroupProperty(std::wstring* groupName, std::wstring* propertyName, int* outValue)
{
    if (handle) {
        NarrowString narrowGroup(*groupName);
        FMOD::EventGroup* group;
        int result = handle->vtbl->getGroup(handle, narrowGroup.c_str(), false, &group);
        if (result == 0) {
            NarrowString narrowProperty(*propertyName);
            int value;
            result = group->vtbl->getProperty(group, narrowProperty.c_str(), &value);
            if (result == 0) {
                *outValue = value;
                return true;
            }
        }
    }
    return false;
}
