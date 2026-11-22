#include <windows.h>
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)

namespace Umbra {
class ReferenceCount {
public:
    void* getUserPointer();
    void setUserPointer(void* p);
    void release();
};
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace PtrVector_AtOrDefault {
extern unsigned int s_default;
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int size();
    __forceinline unsigned inline_size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i < inline_size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* AtOrDefault(unsigned i) { if (i < inline_size()) return &(*this)[i]; return &PtrVector_AtOrDefault::s_default; }
    int pad0;
    T* first;
    T* last;
};
}

namespace Graphics {

class IBaseObject {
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
    virtual void vfA0(int flags);
    virtual unsigned int GetFlags();
};

}

namespace Renderer {
class EclipseUmbraScene {
public:
    void ReleaseUmbraBinding(void* binding);
    void RemoveNode(void* node);
    void RemoveObject(void* objectInterface);
};

// FUNCTION: 0x00467670
void EclipseUmbraScene::RemoveObject(void* objectInterface)
{
    char* esi;
    if (objectInterface != 0) {
        esi = (char*)objectInterface - 8;
    } else {
        esi = 0;
    }
    Graphics::IBaseObject* b = (Graphics::IBaseObject*)(esi + 8);
    unsigned int flags = b->GetFlags();
    if ((flags & 0x100) != 0 && *(void**)(esi + 0x300) != 0) {
        void* binding = *(void**)(esi + 0x300);
        Umbra::ReferenceCount* rc = *(Umbra::ReferenceCount**)binding;
        if (rc != 0) {
            void* p = rc->getUserPointer();
            ECMemory::operator_delete(p);
            rc->setUserPointer(0);
            rc->release();
        }
        ReleaseUmbraBinding(*(void**)(esi + 0x300));
        ECMemory::operator_delete(*(void**)(esi + 0x300));
        *(void**)(esi + 0x300) = 0;
        return;
    }
    Graphics::IRenderable* a = (Graphics::IRenderable*)(esi + 4);
    typedef std::vector<unsigned int>* (__thiscall *GetList)(Graphics::IRenderable*);
    std::vector<unsigned int>* list = reinterpret_cast<GetList>((*reinterpret_cast<void***>(a))[1])(a);
    unsigned int i = 0;
    if ((unsigned int)list->size() > 0) {
        do {
            RemoveNode((void*)*list->AtOrDefault(i));
            i = i + 1;
        } while (i < (unsigned int)list->size());
    }
}

}
