namespace std {
template<class A, class B> struct pair {
    pair();
    int unk0, unk4, unk8;
};
}
namespace ECBase {
template<class T> class ECList {
public:
    int* GetNext_0xC(void* iter);
};
}
class Stub {
public:
    ECBase::ECList<void*>* GetAddress_0x90();
    int* ListFrontOrDefault(void* iter);
};
namespace Renderer {
class EclipseUmbraScene {
public:
    virtual ~EclipseUmbraScene();
    int pad0[3];
    void* unk10;
    void ClearObjectVisibleFlag(void* object);
    __forceinline void ClearList(ECBase::ECList<void*>* list, std::pair<int*, bool>* it, int* node) {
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
    ECBase::ECList<void*>* list = ((Stub*)unk10)->GetAddress_0x90();
    std::pair<int*, bool> it;
    int* node = ((Stub*)list)->ListFrontOrDefault(&it);
    ClearList(list,&it,node);
}
