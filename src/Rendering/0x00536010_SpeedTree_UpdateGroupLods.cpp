// Candidate for 0x00536010 SpeedTree::UpdateGroupLods.
#include <xmmintrin.h>
#include <math.h>

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    class iterator {
        T* ptr;
        const vector* container;
    public:
        __forceinline iterator(T* p, const vector* c) {
            if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
            container=c;
            ptr=p;
        }
        __forceinline T& operator*() const {
            if (container == 0) _invalid_parameter_noinfo();
            if (!(ptr < container->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline iterator begin() { return iterator(first, this); }
    void push_back(const T&);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
    __forceinline T* GetData() { return size() ? &*begin() : 0; }
};
}

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    void SetVisible(bool visible);
    bool IsActive();
    void SetLod(float lod);
    int pad0[2];
    unsigned flags;
    char padFlags[0x20-0xc];
    __m128 position;
    char pad1[0x6c - 0x30];
    unsigned char drawBillboard;
    char pad2[0x74 - 0x6d];
    float lod;
    char pad3[0x118 - 0x78];
    float nearDistanceSquared;
    float farDistanceSquared;
};
}

void GraphicsStructures::SpeedTreeInstance::SetVisible(bool visible)
{
    if (visible) { flags |= 2; return; }
    flags &= 0xfffffffd;
}
bool GraphicsStructures::SpeedTreeInstance::IsActive()
{
    return (flags & 1) != 0;
}

namespace GraphicsStructures {
class SpeedTreeForest {
public:
class ModelGroup {
public:
    int unk0;
    ECBase::ECDynArray<unsigned int> instances;
    ECBase::ECDynArray<unsigned int> listA;
    ECBase::ECDynArray<unsigned int> listB;
    char flag34;
};
};
}

class SpeedTree {
public:
    static void __stdcall UpdateGroupLods(void* batch);
    static float s_lodFactorSquared;
    static float s_lodNearDistanceSq;
    static float s_lodFarDistanceSq;
};

extern char g_captureMovie;
extern __m128 g_speedTreeCameraPosition;
void __cdecl _invalid_parameter_noinfo();

struct __declspec(align(16)) V4 {
    float x, y, z, w;
};

#define TREE_MAX(a,b) ((a) > (b) ? (a) : (b))
#define TREE_MIN(a,b) ((a) < (b) ? (a) : (b))
#define Clamp(v,lo,hi) TREE_MIN(TREE_MAX(v,lo),hi)

// FUNCTION: 0x00536010
void __stdcall SpeedTree::UpdateGroupLods(void* p)
{
    GraphicsStructures::SpeedTreeForest::ModelGroup* batch = (GraphicsStructures::SpeedTreeForest::ModelGroup*)p;
    unsigned int count = batch->instances.size();
    unsigned int* data = batch->instances.GetData();
    batch->listB.Clear(false);
    batch->listA.Clear(false);
    batch->flag34 = 1;
    float factor = SpeedTree::s_lodFactorSquared;
    char cap = g_captureMovie;
    unsigned int i = 0;
    if (count > 0) {
        do {
            GraphicsStructures::SpeedTreeInstance* inst = (GraphicsStructures::SpeedTreeInstance*)data[i];
            unsigned int instId = (unsigned int)inst;
            inst->SetVisible(true);
            if (inst->IsActive()) {
                float nearD, farD;
                if (cap == 0) {
                    nearD = inst->nearDistanceSquared * factor;
                    farD = inst->farDistanceSquared * factor;
                } else {
                    nearD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodNearDistanceSq;
                    farD = SpeedTree::s_lodFactorSquared * SpeedTree::s_lodFarDistanceSq;
                }
                V4 diff;
                *(__m128*)&diff = _mm_sub_ps(g_speedTreeCameraPosition, inst->position);
                float d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                inst->SetLod(1.0f - Clamp((d - nearD) / (farD - nearD), 0.0, 1.0));
                if (!(fabsf(inst->lod) < 0.001f)) {
                    batch->listA.push_back(instId);
                }
                if (inst->drawBillboard != 0) {
                    batch->listB.push_back(instId);
                }
            }
            ++i;
        } while (i < count);
    }
}
