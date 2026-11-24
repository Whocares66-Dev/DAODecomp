#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include <fmod_memoryinfo.h>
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

extern FMOD::EventSystem* g_fmodEventSystem;

// From src/Audio/0x005BF950_EclipsePrivate_CContentBank_FMOD_Unload.cpp
// FUNCTION: 0x005BF950
void EclipsePrivate::CContentBank_FMOD::Unload()
{
    if (handle) {
        handle->release();
        handle = 0;
    }
}

// From src/Audio/0x005BF970_EclipsePrivate_CContentBank_FMOD_GetMemoryUsedKB.cpp
// FUNCTION: 0x005BF970
unsigned int EclipsePrivate::CContentBank_FMOD::GetMemoryUsedKB()
{
    if (handle) {
        unsigned int bytes = 0;
        if (handle->getMemoryInfo(FMOD_MEMBITS_ALL, FMOD_EVENT_MEMBITS_ALL, &bytes, 0) == FMOD_OK) {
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
    if (handle->getNumGroups(&count) != FMOD_OK) {
        return false;
    }
    int i = 0;
    while (i < count) {
        FMOD::EventGroup* group;
        if (handle->getGroupByIndex(i, false, &group) == FMOD_OK) {
            if ((param_1 ? group->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT) : group->loadEventData(FMOD_EVENT_RESOURCE_STREAMS_AND_SAMPLES, FMOD_EVENT_DEFAULT)) == FMOD_OK) {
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
    FMOD::EventSystem* fm = g_fmodEventSystem;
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
        hr = fm->load((path.*narrow)().c_str(), 0, &handle);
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
    FMOD::EventGroup* group;
    FMOD_RESULT r = handle->getGroup(buf.c_str(), false, &group);
    if (r == FMOD_OK) {
        FMOD_RESULT rr;
        if (param_2) rr = group->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT);
        else rr = group->loadEventData(FMOD_EVENT_RESOURCE_STREAMS_AND_SAMPLES, FMOD_EVENT_DEFAULT);
        if (rr == FMOD_OK) {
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
        FMOD_RESULT result = handle->getGroup(narrowGroup.c_str(), false, &group);
        if (result == FMOD_OK) {
            NarrowString narrowProperty(*propertyName);
            int value;
            result = group->getProperty(narrowProperty.c_str(), &value);
            if (result == FMOD_OK) {
                *outValue = value;
                return true;
            }
        }
    }
    return false;
}
