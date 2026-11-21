#include <intrin.h>
// Candidate for 0x004F2D80 Graphics::MaterialObjectInstance::GetMemoryFootprint. Check: python tools/daocheck.py <this file>

namespace std {
    template<class T> struct _Tree {
        struct const_iterator {
            void* _Mycont;
            void* _Ptr;
            void _Inc();
            const_iterator() {}
            __forceinline const_iterator(void* node, void* owner) {
                _Ptr = node;
                _ReadWriteBarrier();
                _Mycont = owner;
            }
            static __forceinline const_iterator Begin(void* node, void* owner) {
                return const_iterator(node, owner);
            }
        };
    };

    template<class K, class V> struct map {
        int pad0;
        void* head;
        unsigned int size;
        char pad1[8];
    };
}

void __cdecl _invalid_parameter_noinfo();

#include "Graphics/IMemoryFootprint.h"
namespace Graphics {
class TextureParameterMap { public: std::map<unsigned, void*> map; int unk14; };
    class MaterialObjectInstance : public IMemoryFootprint {
    public:
        int pad0[0x48/4];
        TextureParameterMap textureParameters;
        std::map<unsigned int, void*> vector4ArrayProviders;
        std::map<unsigned int, void*> vector4Providers;
        std::map<unsigned int, void*> floatProviders;
        void GetMemoryFootprint(int* systemBytes, int* otherBytes);
    };
}

// FUNCTION: 0x004F2D80
void Graphics::MaterialObjectInstance::GetMemoryFootprint(int* systemBytes, int* otherBytes)
{
    struct Scan {
        std::_Tree<int>::const_iterator it;
        bool ok;
    } s;
    std::map<unsigned int, void*>* m;
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += 0xe0;
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = &this->textureParameters.map;
    if (m->size != 0) {
        s.it = std::_Tree<int>::const_iterator(*(void**)m->head, m);
        s.ok = true;
        do {
            *systemBytes += 4;
            if (s.ok == false) break;
            s.it._Inc();
            void* h = m->head;
            if (s.it._Mycont == 0 || s.it._Mycont != m) _invalid_parameter_noinfo();
            if (s.it._Ptr == h) break;
        } while (s.ok != false);
    }
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = &this->vector4Providers;
    if (m->size != 0) {
        s.it = std::_Tree<int>::const_iterator(*(void**)m->head, m);
        s.ok = true;
        do {
            *systemBytes += 0x14;
            if (s.ok == false) break;
            ((std::_Tree<char>::const_iterator*)&s.it)->_Inc();
            void* h = m->head;
            if (s.it._Mycont == 0 || s.it._Mycont != m) _invalid_parameter_noinfo();
            if (s.it._Ptr == h) break;
        } while (s.ok != false);
    }
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = &this->floatProviders;
    if (m->size != 0) {
        void* head=m->head;
        _ReadWriteBarrier();
        s.it._Ptr = *(void**)head;
        _ReadWriteBarrier();
        s.it._Mycont = m;
        s.ok = true;
        do {
            *systemBytes += 8;
            if (s.ok == false) break;
            ((std::_Tree<char>::const_iterator*)&s.it)->_Inc();
            void* h = m->head;
            if (s.it._Mycont == 0 || s.it._Mycont != m) _invalid_parameter_noinfo();
            if (s.it._Ptr == h) break;
        } while (s.ok != false);
    }
}
