extern "C" void __cdecl _invalid_parameter_noinfo();

// best attempt, score 19 (0 = match), GPT-6.1 Terra (Codex): Best score 19, differences +0x56 through +0x72: array bounds selection uses eax/ecx reversed and lays out default before indexed path. Unsigned count and a do-while found flag matched the frame and remaining blocks; tried inline operator variants, temporaries, conditional expressions and goto layouts without improving register selection. Suspect different inlined array accessor source shape.
#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float v[4];
    static void* UnitW();
};
}



namespace GraphicsStructures {
class Object;
class ObjectNode;
class Dependency;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}

namespace GraphicsStructures {

class Dependency {
public:
    virtual ~Dependency();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18();
    int unk4;
    ObjectNode* parent;
};

class ObjectNode {
public:
    virtual ~ObjectNode();                        // slot 0
    virtual void vf4();                           // slot 1
    virtual void vf8();                           // slot 2
    virtual void GetWorldRotation(float* quat4);  // slot 3
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void GetWorldTranslationXYZ(float* xyz);  // slot 29 (+0x74)
    char pad0[0x154 - 4];
    Object* owner;
};

class Object {
public:
    int pad0[0x1f8/4];
    ECBase::ECDynArray<Dependency*> deps;
};

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    Vector3() {
        x = 0.0;
        y = 0.0;
        z = 0.0;
    }
    static __forceinline Vector3& Zero() { static Vector3 s_vector; return s_vector; }
};

class ObjectNodeEmitter : public ObjectNode {
public:
    char pad2[0x470 - sizeof(ObjectNode)];
    float inheritPosition[4];
    char pad3[0x4a0 - 0x480];
    float inheritRotation[4];
    void UpdateParentTransform();
};

}

// FUNCTION: 0x00540300
void GraphicsStructures::ObjectNodeEmitter::UpdateParentTransform()
{
    ObjectNode* parent = 0;
    Object* node = this->owner;
    unsigned size;
    bool found;
    do {
        ECBase::ECDynArray<Dependency*>* deps = &node->deps;
        unsigned i = 0;
        if (!deps->first) size = 0;
        else size = deps->last - deps->first;
        found = false;
        do {
            if (i >= size) break;
            Dependency* dep = (*deps)[i];
            if (dep && dep->vf18() && dep->parent) {
                parent = dep->parent;
                node = parent->owner;
                found = true;
            }
            ++i;
        } while (found != true);
    } while (found == true);
    if (parent != 0) {
        parent->GetWorldTranslationXYZ(this->inheritPosition);
        parent->GetWorldRotation(this->inheritRotation);
    } else {
        *(__m128*)this->inheritPosition = *(__m128*)&Vector3::Zero();
        float* u = (float*)Math::Vector4f::UnitW();
        this->inheritRotation[0] = u[0];
        this->inheritRotation[1] = u[1];
        this->inheritRotation[2] = u[2];
        this->inheritRotation[3] = u[3];
    }
}

