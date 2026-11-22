#pragma once
#ifndef WIN32
#define WIN32
#endif
#define NX_DISABLE_FLUIDS
#define NX_DISABLE_CLOTH
#define NX_DISABLE_SOFTBODY
#include <string.h>
namespace nx_header_workaround {
#include <NxMat34.h>
}
#include <NxPhysics.h>
namespace std {
struct wstring { int pad[7]; wstring(const wstring&); ~wstring(); };
struct ios_base { int pad[0x22]; ~ios_base(); };
template<class T> struct basic_istream : ios_base { basic_istream& operator>>(float&); };
template<class T> struct basic_stringstream : basic_istream<T> { basic_stringstream(); };
}
namespace ECBase { class ECString { public: bool operator==(const wchar_t*); }; }
namespace Physics {
class IPhysicsJoint {
public:
    virtual ~IPhysicsJoint() {}
    virtual void GetActors(void**, void**) = 0;
    virtual const wchar_t* SetProperty(ECBase::ECString&, const std::wstring&) = 0;
};
class JointOwner;
class Joint : public IPhysicsJoint {
public:
    Joint(void* owner);
    virtual ~Joint();
    virtual void GetActors(void** out1, void** out2);
    virtual const wchar_t* SetProperty(ECBase::ECString& name, const std::wstring& value);
    Joint* ScalarDelete(unsigned char flags);
    union { JointOwner* field4; NxJoint* nxJoint; };
};
}

