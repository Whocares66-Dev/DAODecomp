#include "Graphics/MaterialSemantic.h"
namespace Renderer { class Obj { public: virtual void v0(); virtual void v1(); virtual void v2(void*); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(void*); }; }
class Stub { public: int target; Renderer::Obj* GetDword_0x0(); };
void __cdecl _invalid_parameter_noinfo();
namespace Graphics { struct TreeNode; struct TextureParameterMap { int unk0; TreeNode* head; unsigned int size; int unk0C; Stub fallback; }; struct TreeNode { TreeNode* left; TreeNode* parent; TreeNode* right; int unkC; Stub value; }; }
namespace std { template<class T> struct _Tree { struct const_iterator { Graphics::TextureParameterMap* owner; Graphics::TreeNode* node; void _Inc(); }; }; }
namespace Graphics {

class MaterialObject { public: char pad0[8]; Stub handle; int unkC; char pad1[0x60]; unsigned int materialId; MaterialSemantic* semantic; TextureParameterMap textureDefaults; void CollectResourceFootprint(void*); };
struct Iter { std::_Tree<int>::const_iterator it; bool valid; };
}
// FUNCTION: 0x004FEFD0
void Graphics::MaterialObject::CollectResourceFootprint(void* collector) {
    MaterialObject* self = this;
    Stub* h = &handle;
    if (h->target) { Renderer::Obj* obj = h->GetDword_0x0(); void* arg = collector; obj->v8(arg); }
    MaterialSemantic* sem = semantic; if (sem) sem->NotifyPasses((void* volatile&)collector);
    TextureParameterMap* owner = &textureDefaults; Iter i; i.it.owner = 0; i.it.node = 0;
    if (textureDefaults.size) {

        TreeNode* node = owner->head->left;
        bool valid = true;
        i.it.owner = owner; i.it.node = node; i.valid = valid;
        do {
            Stub* p;
            if (valid) { if (!owner) _invalid_parameter_noinfo(); if (node == owner->head) _invalid_parameter_noinfo(); p = &node->value; }
            else p = &self->textureDefaults.fallback;
            if (p->target) {
                if (valid) { if (!owner) _invalid_parameter_noinfo(); if (node == owner->head) _invalid_parameter_noinfo(); p = &node->value; }
                else p = &self->textureDefaults.fallback;
                Renderer::Obj* obj = p->GetDword_0x0(); void* arg = collector; obj->v2(arg);
            }
            if (valid) i.it._Inc(); else break;
            owner = (TextureParameterMap* volatile&)i.it.owner;
            TextureParameterMap* endOwner = &textureDefaults;
            TreeNode* head = endOwner->head;
            if (!owner || owner != endOwner) _invalid_parameter_noinfo();
            node = i.it.node;
            if (node == head) break;
            valid = (bool volatile&)i.valid;
        } while (valid);
    }
}





