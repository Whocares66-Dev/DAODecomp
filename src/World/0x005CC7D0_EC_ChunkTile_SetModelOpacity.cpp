#include <math.h>

#include "Graphics/MaterialStateOverride.h"
namespace PtrVector_AtOrDefault { extern void* s_default; }
namespace std {
template<> class vector<unsigned int> {
public:
    int unk0;
    unsigned* first;
    unsigned* last;
    unsigned size() const;
    __forceinline unsigned InlineSize() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline unsigned& Checked(unsigned i) const { if (!(i < InlineSize())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline unsigned* At(unsigned i) const {
        if (i < InlineSize()) return &Checked(i);
        return (unsigned*)&PtrVector_AtOrDefault::s_default;
    }
};
}
namespace Graphics {
// This entry receives the override pointer in ECX and the remaining arguments on the stack.
// Call-site casts below express that convention without inventing a Graphics class.
bool __cdecl SetMaterialOpacity(MaterialStateOverride* self, int id, float opacity);
class IRenderableNode {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual MaterialObjectInstance* GetMaterialInstance();
    virtual int GetKind();
    int pad0[8];
    unsigned int flags;   // 0x24
    void SyncUmbraProperties(unsigned int oldFlags);
};
}

namespace PtrVector_AtOrDefault {
extern void* s_default;
}

namespace EC {

class ChunkTile {
public:
    void SetModelOpacity(void* model, float opacity, bool depthBias);
};

// FUNCTION: 0x005CC7D0
void ChunkTile::SetModelOpacity(void* model, float opacity, bool depthBias) {
    if (model == 0) {
        return;
    }
    const std::vector<unsigned int>* nodes = ((std::vector<unsigned int>* (__thiscall*)(void*))(*(void***) ((char*)model - 4))[1])((char*)model - 4);
    float bias;
    if (depthBias) bias = -9.999999747378752e-06f; else bias = 0.0f;
    float difference = (float)(opacity - 1.0);
    float distance = fabsf(difference);
    if (!(distance < 0.001f)) {
        // The model argument is dead; reuse its slot for the counter spilled across material calls.
        unsigned& index = *(unsigned*)&model;
        index = 0;
        if (nodes->size() > 0) {
            do {
                Graphics::IRenderableNode* node = (Graphics::IRenderableNode*)*nodes->At(index);
                Graphics::MaterialObjectInstance* mi = node->GetMaterialInstance();
                if (mi != 0 && node->GetKind() == 1) {
                    mi = node->GetMaterialInstance();
                    Graphics::MaterialStateOverride* mso = (Graphics::MaterialStateOverride*)((char*)mi + 0xb4);
                    if (!((bool (__thiscall*)(Graphics::MaterialStateOverride*, int, float))Graphics::SetMaterialOpacity)(mso, 5, opacity)) {
                        if (!mso->IsIdle()) {
                            goto next;
                        }
                        mso->Reset(5);
                        mso->AddState(0xb, 1);
                        mso->AddState(0x2e, *(int*)&bias);
                        mso->AddState(5, 0xc);
                        mso->AddState(6, 0xd);
                        mso->AddState(0, 1);
                        mso->AddState(3, 0);
                        ((bool (__thiscall*)(Graphics::MaterialStateOverride*, int, float))Graphics::SetMaterialOpacity)(mso, 5, opacity);
                    }
                    unsigned int f = node->flags;
                    node->flags = f | 0x20;
                    if ((f | 0x20) != f) {
                        node->SyncUmbraProperties(f);
                    }
                }
            next:
                // Reload the spilled counter after the calls, allowing ESI to hold the override.
                index = *(volatile unsigned*)&model + 1;
                if (index >= nodes->size()) {
                    return;
                }
            } while (true);
        }
    } else {
        unsigned int i = 0;
        if (nodes->size() > 0) {
            do {
                Graphics::IRenderableNode* node = (Graphics::IRenderableNode*)*nodes->At(i);
                Graphics::MaterialObjectInstance* mi = node->GetMaterialInstance();
                if (mi != 0 && node->GetKind() == 1) {
                    mi = node->GetMaterialInstance();
                    Graphics::MaterialStateOverride* mso = (Graphics::MaterialStateOverride*)((char*)mi + 0xb4);
                    if (mso->mode == 5) {
                        mso->End();
                    }
                    unsigned int f = node->flags;
                    node->flags = f & 0xffffffdf;
                    if ((f & 0xffffffdf) != f) {
                        node->SyncUmbraProperties(f);
                    }
                }
                i = i + 1;
            } while (i < nodes->size());
        }

    }
}

}
