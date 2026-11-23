#pragma once

#include <math.h>
#include <xmmintrin.h>
#include <string.h>

#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

struct __declspec(align(16)) Vec3 { float x, y, z; 
};

struct __declspec(align(16)) Vec4a { float x, y, z, w; };
struct __declspec(align(16)) Centre { float x,y,z,w; Centre():x(0),y(0),z(0) {} };

struct __declspec(align(16)) Vector3 {
    float x,y,z,w;
    Vector3() {}
    Vector3(float a,float b,float c):x(a),y(b),z(c) {}
    static __forceinline Vector3* UnitY() { static Vector3 s_vector(0,1,0); return &s_vector; }
    static Vector3* Normalized(Vector3*, const Vector3*);
    static void Normalized(void*,void*);
    static float SignedAngleBetween(void*,void*);
    static float Elevation(const Vector3*);
    static void* DivideScalar(void*,void*,float);
    Vector3 operator-(const Vector3& b) const { __declspec(align(16)) Vector3 r; *(__m128*)&r = _mm_sub_ps(*(__m128*)this,*(__m128*)&b); return r; }
};
struct __declspec(align(16)) Vec4f { float x,y,z,w; };
namespace Math {
struct Vector3 { static void Normalized(Vector3*,const Vector3*); };
#pragma pack(push, 4)
struct Vector4f {
    union { __m128 value; struct { float x,y,z,w; }; };
    Vector4f() {}
    __forceinline Vector4f(__m128 v):value(v) {}
    __forceinline void operator+=(__m128 v) { value=_mm_add_ps(value,v); }
    void* Add(void*,void*);
};
#pragma pack(pop)
}
class Quaternion { public: Quaternion() {} Quaternion& operator=(const Quaternion& o) { x=o.x; y=o.y; z=o.z; w=o.w; return *this; } static Vector3* RotateVector(Vector3*,const Quaternion*,const Vector3*); static Quaternion FromYawPitchRoll(float,float,float); float x,y,z,w; };
#include <xutility>
namespace std {
template<class T> struct list { int pad[4]; list(int); ~list() throw(); void push_back(const T&); void _Tidy() throw(); template<class U> void ListRemoveValue(U*); };
template<class T> class vector { public:
    vector(unsigned int); void _Tidy() throw(); ~vector() { _Tidy(); }
    void push_back(const T&); void push_back(T&);
    int allocator; T *first,*last,*end;
    unsigned size() const;
    __forceinline unsigned _Size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { if(i>=_Size()) _invalid_parameter_noinfo(); return first[i]; }
    void resize(unsigned); void resize(unsigned,T);
    void clear() { T* l=last; if (first>l) _invalid_parameter_noinfo(); T* f=first; if (f>last) _invalid_parameter_noinfo(); if (f!=l) { int n=last-l; T* p=f+n; if (n>0) memmove_s(f,n*sizeof(T),l,n*sizeof(T)); last=p; } }
};
}
namespace ECBase {
template<class T> struct ECStaticArray { static T s_default; };
template<class T> struct ECDynArray : std::vector<T> { static T s_default; void RemoveAt(unsigned); explicit ECDynArray(unsigned n):std::vector<T>(n) {} __forceinline T& operator[](unsigned i) { return i<this->_Size()?std::vector<T>::operator[](i):(T&)ECDynArray<int>::s_default; } };
}
namespace Core { template<class T> struct ListQueue { int pad[4]; ListQueue(int); ~ListQueue() throw() { ((std::list<T>*)this)->_Tidy(); } void push_back(const T&); template<class U> void ListRemoveValue(U*); }; class PointerArray { public: void DeleteAllRaw(); void Free(); }; template<class T> int VectorIndexOf(std::vector<T>*,T*); template<class T> void VectorReserveIfLarger(unsigned); }
template<class T> class FixedArray { public: T* data; unsigned count; FixedArray(unsigned); ~FixedArray() throw() { ((Core::PointerArray*)this)->Free(); } void Resize(unsigned); void DeleteAllRaw() { ((Core::PointerArray*)this)->DeleteAllRaw(); } void Free() { ((Core::PointerArray*)this)->Free(); } unsigned Size() const { return count; } __forceinline unsigned ReloadSize() const { _ReadWriteBarrier(); return count; } T* SlotAt(unsigned i) { return i>=count?&ECBase::ECStaticArray<T>::s_default:data+i; } __forceinline T& operator[](unsigned i) { return i >= count ? ECBase::ECStaticArray<T>::s_default : data[i]; } T At(unsigned i) { return *SlotAt(i); } };
void* operator_new(unsigned int);

class MeleeRing {
public:
    static void* operator new(unsigned int size) { return operator_new(size); }
    __declspec(noinline) void ClampRadius();
    __declspec(noinline) void ValidateCountIndex();
    void WrapAngle(void* degrees);
    static float __stdcall ArcLength(float start, float end);
    unsigned int FloorToPlace(float degrees);
    unsigned int CeilToPlace(float degrees);
    static bool __stdcall PlaceFree(void* place, unsigned int id, bool nearOK);
    __declspec(noinline) Vec3 PointAtRingHeight(const Vec3& point);
    unsigned int PlaceOfPoint(void* point);
    __declspec(noinline) unsigned int WrapPlaceIndex(int index);
    ~MeleeRing() throw();
    struct Place;
    struct PlaceArray {
        Place** data;
        unsigned int count;

        __forceinline Place*& operator[](unsigned int index)
        {
            if (index >= count)
                return ECBase::ECStaticArray<Place*>::s_default;
            return data[index];
        }
    };
    bool PlaceFree(Place* place, unsigned int id, bool nearOK);
    bool RunFree(int start, unsigned int span, unsigned int id, bool nearOK);
    bool PointFits(float* point, int areaId, float radius);
    void ClearDisabled();
    void ClearNearOnly();
    void ClearClaimMargin(unsigned int id);
    void ClearBodyMargin(unsigned int id);
    void MarkDisabledArc(float facing);
    struct Slot {
        unsigned int id;
        float val;
        Slot() { val = 65505.0f; id = 0xffffffff; }
        __forceinline void Clear() { val = 65505.0f; id = 0xffffffff; }

    };
    void BuildPlaces();
    void* PlaceMiddle(void* param_1, unsigned int* param_2);
    Vector3* PlaceDirection(Vector3* out, unsigned int* index);
    Math::Vector3* PlaceDirection(Math::Vector3* out, unsigned int* index);
    bool PlaceFacesAway(unsigned int* index, const Math::Vector4f* point);
    bool PlaceCoveredByCircle(unsigned int* idx, void* circle, float radius);
    static unsigned int s_claimMarginPlaces;
    void MarkClaimMargin(int from, int to, unsigned int id);
    void MarkMargin(int low, int high, unsigned int id);
    float* PlaceDirection(float* out, float* lowCorner);
    bool PlaceCoveredByCircle(float* lowCorner, float* point, float width);
    unsigned int WidthInPlaces(float width);
    static float s_standPointMinStep;
    bool StandPoint(Math::Vector4f* out, unsigned int index, unsigned int areaId, float dist, float den, float space, bool nearOK);
    struct Place {
        union { unsigned lowCorner; unsigned index; }; unsigned highCorner;
        union { bool disabled; }; union { bool nearOnly; bool blocked; bool unk9; }; char padA[2];
        Slot slot;
        union { unsigned bodyMarginId; unsigned slot14; int unk14; };
        union { unsigned claimId; unsigned slot18; int unk18; };
        union { unsigned claimMarginId; unsigned slot1c; int unk1C; };
    };
    void ClearBody(unsigned int id);
    __forceinline Place* PlaceAt(unsigned int i) { return places.At(i); }
    __forceinline static void SetId(int* dst) { *dst = -1; }
    void Clear();
    MeleeRing();
    void ReleaseClaim(unsigned int id);
    __declspec(align(16)) Centre centre;
    unsigned int PlaceOfPoint(const Vec3& point);
    bool StandPoint(Vec3* out, unsigned int index, unsigned int areaId, float distance, float standRadius, float space, bool nearOK);
    bool RunFree(unsigned int index, unsigned int count, unsigned int id, bool nearOK);
    bool Claim(Vec3* out, unsigned int id, unsigned int areaId, const Vec3* position, float space, float offset, bool claim);
    void GetBodiesInArc(std::vector<unsigned int>* out, float start, float end);
    __declspec(noinline) unsigned int PlaceOfPoint(Math::Vector4f* point);
    __declspec(noinline) bool PlaceFacesAway(Place* place, Math::Vector4f* point);
    __declspec(noinline) bool PlaceCoveredByCircle(Place* place, Math::Vector4f* circle, float radius);
    void PlacesCoveredBy(std::vector<unsigned int>* out, Math::Vector4f* point, float radius);
    __forceinline void markPlaces(unsigned int id, Vec3& p, Math::Vector4f& q, float radius, float dist) {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> hits(i);
        typedef void (__thiscall *ReserveCall)(std::vector<unsigned int>*, unsigned);
        ((ReserveCall)&Core::VectorReserveIfLarger<unsigned int>)(&hits, places.count >> 1);
        PlacesCoveredBy(&hits, &q, radius);
        unsigned int count = hits._Size();
        for (i = 0; i < count; ++i) {
            Place* pl = places[hits[i]];
            if (pl->slot.id == 0xffffffff || dist < pl->slot.val) {
                pl->slot.val = dist;
                pl->slot.id = id;
            }
            pl->claimId = -1;
            pl->claimMarginId = -1;
            pl->bodyMarginId = -1;
        }
        if (count > 0) {
            unsigned int idx = PlaceOfPoint(&p);
            unsigned int h = (count - 1) >> 1;
            MarkMargin((int)(idx - h) - 1, (int)(idx + h + 1), id);
        }
    }
    void MarkPerceivedBody(unsigned int id, const Vec3& position, float radius);
    /*__m128 centre;  // +0x0 own, 1 files; also: Math::Vector4f centre (own, 1 files), Vec4f centre (own, 1 files), ? centre (own, 7 files); overlapped by weaker: ? cy +0x4, ? cz +0x8, ? unkC +0xC
    */
    float radius;  // +0x10 own, 11 files; also: ? radius (used, 2 files)
    float degreesPerPlace;  // +0x14 own, 12 files
    int countIndex;  // +0x18 own, 13 files
    float disabledStart;  // +0x1C own, 8 files
    float disabledEnd;  // +0x20 own, 7 files
    float offset;  // +0x24 own, 6 files
    bool updateAlways;  // +0x28 own, 2 files; also: unsigned char updateAlways (used, 1 files)
    char pad_0029[0x3];  // +0x29 unproven
    int crustId;  // +0x2C own, 2 files; also: int index (used, 1 files)
    Core::ListQueue<unsigned int> claimants;  // +0x30 own, 3 files [width from tsv]; also: Core::ListQueue<unsigned int> claimants (own, 2 files), Core claimants (own, 1 files)
    FixedArray<Math::Vector4f*> corners; /* Math::Vector4f** cornerData;  // +0x40 own, 2 files; also: FixedArray<Math::Vector4f*> corners (own, 1 files), FixedArray<unsigned int> corners (own, 1 files), Core::PointerArray corners (own, 1 files)
    int cornerCount;  // +0x44 own, 1 files; also: unsigned int cornerCount (own, 1 files)
    */
    FixedArray<Place*> places;  // +0x48 own, 7 files [width from tsv]; also: Place** placesData (own, 4 files), PlaceArray places (own, 3 files), FixedArray<unsigned int> places (own, 1 files); overlapped by weaker: unsigned int placesCount +0x4C, Core::PointerArray corners +0x38
};
