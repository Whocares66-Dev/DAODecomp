#include <intrin.h>
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
#include "Graphics/TextureParameterMap.h"  // verified class header (tools/adopt.py)
// Candidate for 0x004F2D80 Graphics::MaterialObjectInstance::GetMemoryFootprint. Check: python tools/daocheck.py <this file>

template<> void DAO_WStringMultimapTree::const_iterator::_Inc();
template<> void std::map<unsigned int, void*>::_Mybase::const_iterator::_Inc();

struct DAO_WStringMultimapTreeAccess : DAO_WStringMultimapTree {
    using DAO_WStringMultimapTree::_Nodeptr;
};
typedef std::map<unsigned int, void*> ProviderMap;
struct ProviderTreeAccess : ProviderMap {
    using ProviderMap::_Myhead;
    using ProviderMap::_Mysize;
};
struct ScanIterator : DAO_WStringMultimapTree::const_iterator {
    using DAO_WStringMultimapTree::const_iterator::_Ptr;
    __forceinline ScanIterator() {}
    __forceinline ScanIterator(void* node, const std::_Container_base* owner) {
        _Ptr = (_NodePointer)node;
        _ReadWriteBarrier();
        _Mycont = owner;
    }
private:
    typedef DAO_WStringMultimapTreeAccess::_Nodeptr _NodePointer;
};
struct ProviderIterator : ProviderMap::const_iterator {
    using ProviderMap::const_iterator::_Ptr;
};

void __cdecl _invalid_parameter_noinfo();

#include "Graphics/IMemoryFootprint.h"
namespace Graphics {

    class MaterialObjectInstance : public IMemoryFootprint {
    public:
        int pad0[0x48/4];
        TextureParameterMap textureParameters;
        std::map<unsigned int, void*> vector4ArrayProviders;
        char vector4ArrayProviderPadding[8];
        std::map<unsigned int, void*> vector4Providers;
        char vector4ProviderPadding[8];
        std::map<unsigned int, void*> floatProviders;
        char floatProviderPadding[8];
        void GetMemoryFootprint(int* systemBytes, int* otherBytes);
    };
}

// FUNCTION: 0x004F2D80
void Graphics::MaterialObjectInstance::GetMemoryFootprint(int* systemBytes, int* otherBytes)
{
    struct Scan {
        ScanIterator it;
        bool ok;
    } s;
    ProviderTreeAccess* m;
    *systemBytes = 0;
    *otherBytes = 0;
    *systemBytes += 0xe0;
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = (ProviderTreeAccess*)&this->textureParameters;
    if (m->_Mysize != 0) {
        s.it = ScanIterator(*(void**)m->_Myhead, m);
        s.ok = true;
        do {
            *systemBytes += 4;
            if (s.ok == false) break;
            s.it._Inc();
            void* h = m->_Myhead;
            if (s.it._Mycont == 0 || s.it._Mycont != m) _invalid_parameter_noinfo();
            if ((void*)s.it._Ptr == h) break;
        } while (s.ok != false);
    }
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = (ProviderTreeAccess*)&this->vector4Providers;
    if (m->_Mysize != 0) {
        s.it = ScanIterator(*(void**)m->_Myhead, m);
        s.ok = true;
        do {
            *systemBytes += 0x14;
            if (s.ok == false) break;
            ((ProviderIterator*)&s.it)->_Inc();
            void* h = m->_Myhead;
            if (s.it._Mycont == 0 || s.it._Mycont != m) _invalid_parameter_noinfo();
            if ((void*)s.it._Ptr == h) break;
        } while (s.ok != false);
    }
    s.it._Mycont = 0;
    s.it._Ptr = 0;
    m = (ProviderTreeAccess*)&this->floatProviders;
    if (m->_Mysize != 0) {
        void* head=m->_Myhead;
        _ReadWriteBarrier();
        s.it._Ptr = (DAO_WStringMultimapTreeAccess::_Nodeptr)*(void**)head;
        _ReadWriteBarrier();
        s.it._Mycont = m;
        s.ok = true;
        do {
            *systemBytes += 8;
            if (s.ok == false) break;
            ((ProviderIterator*)&s.it)->_Inc();
            void* h = m->_Myhead;
            if (s.it._Mycont == 0 || s.it._Mycont != m) _invalid_parameter_noinfo();
            if ((void*)s.it._Ptr == h) break;
        } while (s.ok != false);
    }
}
