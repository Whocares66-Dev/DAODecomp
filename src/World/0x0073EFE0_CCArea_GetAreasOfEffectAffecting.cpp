// Candidate for 0x0073EFE0 CCArea::GetAreasOfEffectAffecting.

class CCObject;
class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace Math { struct Vector4f; }
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : static_cast<unsigned int>(last - first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    void push_back(const T& value);
};
}
// VC8 passes the vector in ECX and the element reference on the stack.
template<class T> struct StackReference {
    const T& value;
};

namespace Core {
template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key);
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CCObject { public:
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
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual int vf180(const Math::Vector4f& position);
};

class CCArea {
public:
    int pad0[0x1C0/4];
    ECBase::ECDynArray<unsigned int> triggerAndAreaOfEffectIds;

    int GetAreasOfEffectAffecting(const Math::Vector4f& position, std::vector<unsigned int>& outIds);
};

// FUNCTION: 0x0073EFE0
int CCArea::GetAreasOfEffectAffecting(const Math::Vector4f& position, std::vector<unsigned int>& outIds)
{
    int result = 0;
    for (unsigned int i = 0; i < triggerAndAreaOfEffectIds.size(); i += 1) {
        StackReference<unsigned int> id = {triggerAndAreaOfEffectIds[i]};
        if (!Core::VectorContains(outIds, id)) {
            CCObject* obj = g_clientExoApp->GetObjectById(triggerAndAreaOfEffectIds[i]);
            if (obj != 0) {
                if (obj->vf180(position) != 0) {
                    result = 1;
                    outIds.push_back(triggerAndAreaOfEffectIds[i]);
                }
            }
        }
    }
    return result;
}
