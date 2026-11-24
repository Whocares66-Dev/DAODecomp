#include "Stub.h"
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"
namespace std { class wstring; template<class T> class vector { public: unsigned size(); }; }
namespace GUI { namespace HeadPreset { struct ModelWeight { int unk0, unk4; float weight; }; } }
namespace ECBase {
template<class T> class ECDynArray {
public:
    int alloc; T* volatile first; T* last; static T s_default;
    __forceinline T& At(unsigned i) const {
        T* begin = first;
        if (i < (unsigned)(begin ? last - begin : 0)) return first[i];
        return s_default;
    }
};
}
class Vector3 {
public:
 float x,y,z;
 void* CopyXYZ(void*);
 static void* Zero();
 static bool NotEquals(const Vector3*,const Vector3*);
};
namespace Math { __declspec(align(16)) struct Vector4f { float x,y,z,w; }; }
namespace stdext { template<class K,class V> class hash_map { public: V& operator[](const K&); }; }
namespace GraphicsStructures {
class ObjectNodeBlueprint;
class Morph {
public:
 struct NodeInfo { int unk0; Vector3 translation; };
 char pad0[0x24]; stdext::hash_map<std::wstring,NodeInfo> nodes;
 bool HasNode(const std::wstring*);
 ObjectNodeBlueprint* FindBlueprintNode(GUI::HeadPreset::ModelWeight*,const std::wstring*);
};
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
 virtual ~ObjectNodeBlueprint(); virtual void GetMemoryFootprint(int*, int*);
 virtual void Instantiate() = 0; virtual void GetNodeSize() = 0;
 virtual int GetTreeSize(int); virtual int GetFilteredTreeSize(); virtual void ResolveTargetNode();
 virtual void ApplyMorph(void*,const void*,char);
 char pad0[0x20-4]; float translation[4];
 std::wstring* GetAddress_0xC0();
};
}
// FUNCTION: 0x00572290
void GraphicsStructures::ObjectNodeBlueprint::ApplyMorph(void* morphHandle, const void* weights, char apply)
{
 if (!apply || !*(int*)morphHandle) return;
 Vector3 acc;
 acc.x=0.0f; acc.y=0.0f; acc.z=0.0f;
 std::wstring* key = GetAddress_0xC0();
 bool has = ((GraphicsStructures::Morph*)(((Stub*)morphHandle)->GetDword_0x0()))->HasNode(key);
 const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>* w = (const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>*)weights;
 for (unsigned i=0; i<((std::vector<GUI::HeadPreset::ModelWeight>*)weights)->size(); ++i) {
   if (has || w->At(i).weight != 0.0f) {
     ObjectNodeBlueprint* node = ((GraphicsStructures::Morph*)(((Stub*)morphHandle)->GetDword_0x0()))->FindBlueprintNode(&w->At(i),key);
     if (node) {
       Math::Vector4f base; ((Vector3*)&base)->CopyXYZ(&acc);
       Math::Vector4f diff;
       *(__m128*)&diff = _mm_sub_ps(*(__m128*)node->translation, *(__m128*)translation);
       float factor = w->At(i).weight;
       Math::Vector4f scaled;
       scaled.x=factor*diff.x; scaled.y=factor*diff.y; scaled.z=factor*diff.z;
       Math::Vector4f sum;
       *(__m128*)&sum = _mm_add_ps(*(__m128*)&base,*(__m128*)&scaled);
       acc.x=sum.x; acc.y=sum.y; acc.z=sum.z;
     }
   }
 }
 if (has || Vector3::NotEquals(&acc,(const Vector3*)Vector3::Zero())) {
    Morph* m = ((GraphicsStructures::Morph*)(((Stub*)morphHandle)->GetDword_0x0()));
    Vector3* result = &m->nodes[*key].translation;
    result->x=acc.x; result->y=acc.y; result->z=acc.z;
 }
}
