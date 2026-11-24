#include "Math/Vector4f.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& element(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return element(i);
        return s_default;
    }
    static T s_default;
};
template<class T> T ECDynArray<T>::s_default;
}

class CCObject {
public:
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
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual CCObject* GetObjectById(unsigned int objectId);
    int pad0[0x3e];  // data starts at +0x10: a 16-aligned class pads after its vfptr
    ECBase::ECDynArray<unsigned int> attachedIds;
    int pad1[0x2];
    Math::Vector4f position;
    void SetPosition(const Math::Vector4f* pos, bool force);
    void MoveLinkedObjects();
};

// FUNCTION: 0x006969F0
void CCObject::MoveLinkedObjects()
{
    unsigned int i = 0;
    unsigned int* p;
    while (i < attachedIds.size()) {
        unsigned int id = attachedIds[i];
        CCObject* obj = (CCObject*)GetObjectById(id);
        if (obj != 0) {
            obj->SetPosition(&position, false);
        }
        ++i;
    }
}






