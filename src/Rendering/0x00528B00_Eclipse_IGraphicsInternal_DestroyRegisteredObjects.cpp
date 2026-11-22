#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
__forceinline int ObjectCount(const std::vector<Graphics::IBaseObject*>& v) { return v.first == 0 ? 0 : ((char*)v.last-(char*)v.first)>>2; }
__forceinline Graphics::IBaseObject*& ObjectFront(std::vector<Graphics::IBaseObject*>& v) { return *std::vector<Graphics::IBaseObject*>::iterator(v.first,&v); }
__forceinline Graphics::IBaseObject** ObjectBegin(std::vector<Graphics::IBaseObject*>& v) {
    return ObjectCount(v) ? &ObjectFront(v) : 0;
}
__forceinline Graphics::IBaseObject** ObjectEnd(std::vector<Graphics::IBaseObject*>& v) {
    return ObjectCount(v) ? &*(std::vector<Graphics::IBaseObject*>::iterator(v.last,&v)-1)+1 : 0;
}
namespace Eclipse {
class IGraphicsInternal {
public:
    int unk0;
    std::vector<Graphics::IBaseObject*> objects;
    char pad14[0x58-0x14];
    Graphics::ISceneInstance* field58;
    bool DestroyRegisteredObjects();
};
}
// FUNCTION: 0x00528B00
bool Eclipse::IGraphicsInternal::DestroyRegisteredObjects() {
    Graphics::IBaseObject** it = ObjectBegin(objects);
    while (it != ObjectEnd(objects)) {
        field58->RemoveObject(*it, false);
        delete *it;
        ++it;
    }
    return true;
}


