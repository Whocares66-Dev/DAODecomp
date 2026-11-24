#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int pad; T* first; T* last; T* limit;
    class iterator {
    public:
        const vector* cont; T* ptr;
        __forceinline iterator(T* p, const vector* c) {
            if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
            cont = c; ptr = p;
        }
        __forceinline T& operator*() const {
            if (!cont) _invalid_parameter_noinfo();
            if (!(ptr < cont->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        __forceinline iterator& operator+=(int n) {
            if (!cont) _invalid_parameter_noinfo();
            if (!(ptr+n <= cont->last && ptr+n >= cont->first)) _invalid_parameter_noinfo();
            ptr += n; return *this;
        }
        __forceinline iterator operator-(int n) const { iterator t = *this; return t += -n; }
    };
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline bool empty() const { return size()==0; }
    __forceinline iterator begin() { return iterator(first,this); }
    __forceinline iterator end() { return iterator(last,this); }
    __forceinline T& front() { return *begin(); }
    __forceinline T& back() { return *(end()-1); }
    __forceinline T* Begin() { if (!empty()) return &front(); return 0; }
    __forceinline T* End() { if (!empty()) return &back()+1; return 0; }
};
}


struct Vec3 { float x,y,z; };
namespace EC { namespace Cutscene {
class Actor {
public:
    struct BlendGadRecord { float weight; Vec3 position; Quaternion orientation; int unk20; };
    float* GetStageLocalPosition(float* out);
    float* GetStageLocalOrientation(float* out);
    void SetStageLocalOrientation(const Quaternion&,int);
    void SetStagePlace(const Math::Vector4f*,int);
    void AddBlendGad(float,float*,float*);
    void ApplyExtendedGads();
    int pad0[0x548/4];
    std::vector<BlendGadRecord> extendedList;
};
}}
// FUNCTION: 0x007D84A0
void EC::Cutscene::Actor::ApplyExtendedGads() {
    BlendGadRecord* cur = extendedList.Begin();
    for (; cur != extendedList.End(); ++cur) {
        if (cur->weight < 0.0f) {
            Math::Vector4f offset;
            offset.x=cur->position.x; offset.y=cur->position.y; offset.z=cur->position.z;
            Math::Vector4f pos;
            Math::Vector4f sum;
            float* p=GetStageLocalPosition((float*)&pos);
            _mm_store_ps((float*)&sum,_mm_add_ps(_mm_load_ps(p),_mm_load_ps((float*)&offset)));
            SetStagePlace(&sum,0);
            Math::Vector4f ori;
            Quaternion product;
            SetStageLocalOrientation(*Quaternion::Multiply(&product,cur->orientation,*(Quaternion*)GetStageLocalOrientation((float*)&ori)),0);
        } else {
            Math::Vector4f pos; pos.x=cur->position.x; pos.y=cur->position.y; pos.z=cur->position.z;
            AddBlendGad(cur->weight,(float*)&pos,(float*)&cur->orientation);
        }
    }
}

