extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
struct Vector3f {
    float x;
    float y;
    float z;
};
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f* NormalizeW();
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void GetWorldTranslation(float* out);
    virtual void vf0C();
    virtual void vf10();
    virtual void UpdateAndGetWorldRotation(Math::Vector4f* out);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < size()) {
            return (*this)[i];
        }
        return s_default;
    }
};
}

namespace GraphicsStructures {
class Object {
public:
    void GetSnapToPointRotation(float* out, unsigned int index);
private:
    int pad0[0xB8 / 4];
    ECBase::ECDynArray<ObjectNode*> snapToPointNodes;
};
}

// FUNCTION: 0x00547EF0
void GraphicsStructures::Object::GetSnapToPointRotation(float* out, unsigned int index)
{
    if (index < snapToPointNodes.size()) {
        ObjectNode* node = snapToPointNodes.At(index);
        Math::Vector4f local;
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 0.0f;
        local.w = 1.0f;
        node->UpdateAndGetWorldRotation(&local);
        out[0] = local.x;
        out[1] = local.y;
        out[2] = local.z;
        out[3] = local.w;
        return;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
}

