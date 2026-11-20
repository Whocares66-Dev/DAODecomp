extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace GraphicsStructures { class ObjectNodeLight { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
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
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void RefreshBrightness(); }; }

namespace General {
template<class T> class SafePointer {
public:
    T* value; int unk4;
    __declspec(noinline) T* Get() { return value; }
};
}

namespace Renderer {
class ObjectNodeLightReference { public: int pad0[6]; GraphicsStructures::ObjectNodeLight* unk18; };
template<class T> class VectorAtOrEmpty { public: static T s_default; };

class LightList {
public:
    char pad0[0xc];
    General::SafePointer<ObjectNodeLightReference>* begin;
    General::SafePointer<ObjectNodeLightReference>* end;
    unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
    General::SafePointer<ObjectNodeLightReference>& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(begin + i);
    }
    General::SafePointer<ObjectNodeLightReference>* At(unsigned i) {
        if (i < size()) return &(*this)[i]; return &VectorAtOrEmpty<General::SafePointer<ObjectNodeLightReference> >::s_default;
    }
    void RefreshBrightness();
    static General::SafePointer<ObjectNodeLightReference> s_default;
};
}

class Stub {
public:
    char* value;
    __declspec(noinline) char* GetDword_0x0() { return value; }
};

// FUNCTION: 0x00462790
void Renderer::LightList::RefreshBrightness()
{
    int count;
    if (begin == 0) {
        count = 0;
    } else {
        count = (int)(end - begin);
    }
    int i = 0;
    if (count > 0) {
        General::SafePointer<ObjectNodeLightReference>* e;
        do {
            e = At(i);
            if (e->Get()->unk18) {
                e->Get()->unk18->RefreshBrightness();
            }
            ++i;
        } while (i < count);
    }
}

