// Keep the verified header string representation separate from the VC8 STL string.
#define wstring MaterialSemanticWString
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
#undef wstring

#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
#include "Graphics/TextureParameterMap.h"  // verified class header (tools/adopt.py)
namespace Renderer { class Obj { public: virtual void v0(); virtual void v1(); virtual void v2(void*); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(void*); }; }
class Stub { public: int target; Renderer::Obj* GetDword_0x0(); };
void __cdecl _invalid_parameter_noinfo();
template<> void DAO_WStringMultimapTree::const_iterator::_Inc();
struct TextureMapAccess : Graphics::TextureParameterMap {
    using Graphics::TextureParameterMap::_Myhead;
    using Graphics::TextureParameterMap::_Mysize;
    typedef _Nodeptr NodePtr;
};
struct FootprintTreeAccess : DAO_WStringMultimapTree { typedef _Nodeptr NodePtr; };
struct FootprintIterator : DAO_WStringMultimapTree::const_iterator {
    using DAO_WStringMultimapTree::const_iterator::_Ptr;
};
namespace Graphics {

class MaterialObject { public: char pad0[8]; Stub handle; int unkC; char pad1[0x60]; unsigned int materialId; MaterialSemantic* semantic; TextureParameterMap textureDefaults; void CollectResourceFootprint(void*); };
struct Iter { FootprintIterator it; bool valid; };
}
// FUNCTION: 0x004FEFD0
void Graphics::MaterialObject::CollectResourceFootprint(void* collector) {
    MaterialObject* self = this;
    Stub* h = &handle;
    if (h->target) { Renderer::Obj* obj = h->GetDword_0x0(); void* arg = collector; obj->v8(arg); }
    MaterialSemantic* sem = semantic; if (sem) sem->NotifyPasses((void* volatile&)collector);
    TextureMapAccess* owner = (TextureMapAccess*)&textureDefaults; Iter i; i.it._Mycont = 0; i.it._Ptr = 0;
    if (textureDefaults.size()) {

        TextureMapAccess::NodePtr node = owner->_Myhead->_Left;
        bool valid = true;
        i.it._Mycont = owner; i.it._Ptr = (FootprintTreeAccess::NodePtr)node; i.valid = valid;
        do {
            Stub* p;
            if (valid) { if (!owner) _invalid_parameter_noinfo(); if (node == owner->_Myhead) _invalid_parameter_noinfo(); p = (Stub*)&node->_Myval.second; }
            else p = (Stub*)&self->textureDefaults.defaultValue;
            if (p->target) {
                if (valid) { if (!owner) _invalid_parameter_noinfo(); if (node == owner->_Myhead) _invalid_parameter_noinfo(); p = (Stub*)&node->_Myval.second; }
                else p = (Stub*)&self->textureDefaults.defaultValue;
                Renderer::Obj* obj = p->GetDword_0x0(); void* arg = collector; obj->v2(arg);
            }
            if (valid) i.it._Inc(); else break;
            owner = (TextureMapAccess* volatile&)i.it._Mycont;
            TextureMapAccess* endOwner = (TextureMapAccess*)&textureDefaults;
            TextureMapAccess::NodePtr head = endOwner->_Myhead;
            if (!owner || owner != endOwner) _invalid_parameter_noinfo();
            node = (TextureMapAccess::NodePtr)i.it._Ptr;
            if (node == head) break;
            valid = (bool volatile&)i.valid;
        } while (valid);
    }
}





