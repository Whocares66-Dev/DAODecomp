extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool keep);
};
}
struct Elem12A {
    int pad[3];
};

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    char pad0[0x4c0];
    unsigned char flag4C0;
    char pad1[3];
    int pad2[4];
    float f4D4;
};
}

namespace std {
template<class T> struct vector {
    static T s_default;
    int unk0;
    T* first;
    T* last;
    int unk10;
    __forceinline int Size() {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& at(unsigned int index) {
        if (!(index < (unsigned int)Size())) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline T* At(unsigned int index) {
        if (first != 0) {
            if (index < (unsigned int)Size()) {
                return &at(index);
            }
        }
        return &s_default;
    }
};
}

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    bool VectorContains(unsigned int* value);
    template<class T> void VectorRemoveValue(T value);
};

namespace GraphicsStructures {
class Object {
public:
    void UnbindEmittersFromPhysics(void* effectInterface);
private:
    char pad0[0x88];
    Core attachedObjects;
    char pad1[0xc];
    std::vector<ObjectNodeEmitter*> emitters;
};
}

// FUNCTION: 0x0054E0C0
void GraphicsStructures::Object::UnbindEmittersFromPhysics(void* effectInterface)
{
    GraphicsStructures::Object* obj;
    if (effectInterface != 0) {
        obj = (GraphicsStructures::Object*)((char*)effectInterface - 8);
    } else {
        obj = 0;
    }
    effectInterface = obj;
    if (attachedObjects.VectorContains((unsigned int*)&effectInterface)) {
        attachedObjects.VectorRemoveValue(&effectInterface);
        unsigned int count = obj->emitters.Size();
        for (unsigned int i = 0; i < count; ++i) {
            ObjectNodeEmitter* em = *obj->emitters.At(i);
            if (em != 0) {
                em->flag4C0 = 0;
                ((ECBase::ECDynArray<Elem12A>*)((char*)em + 0x4c4))->Clear(false);
                em->f4D4 = 0.0f;
            }
        }
    }
}
