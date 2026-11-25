#include "ECBase/ECList.h"
#include "Stub.h"
// the cursor's constructor is out of line in the exe (0x005389F0, folded)
template<> std::pair<std::list<void*>::iterator, bool>::pair();
namespace Renderer {
class EclipseUmbraScene {
public:
    virtual ~EclipseUmbraScene();
    int pad0[3];
    void* unk10;
    void ClearObjectVisibleFlag(void* object);
    __forceinline void ClearList(ECBase::ECList<void*>* list, ECBase::ECList<void*>::Cursor* it, void** node) {
        for (;;) {
            if (!*node) return;
            ClearObjectVisibleFlag((char*)*node + 8);
            if (*(node = list->GetNext_0xC(it))) continue;
            break;
        }
    }
    void ClearObjectsVisibleFlag();
};
}
// FUNCTION: 0x00467000
void Renderer::EclipseUmbraScene::ClearObjectsVisibleFlag()
{
    ECBase::ECList<void*>* list = (ECBase::ECList<void*>*)((Stub*)unk10)->GetAddress_0x90();
    ECBase::ECList<void*>::Cursor it;
    void** node = list->GetFirst(&it);
    ClearList(list, &it, node);
}
