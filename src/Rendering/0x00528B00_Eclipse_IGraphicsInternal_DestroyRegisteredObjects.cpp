#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
__forceinline int ObjectCount(const std::vector<Graphics::IBaseObject*>& v) { return (int)v.size(); }
__forceinline Graphics::IBaseObject*& ObjectFront(std::vector<Graphics::IBaseObject*>& v) { return *v.begin(); }
__forceinline Graphics::IBaseObject** ObjectBegin(std::vector<Graphics::IBaseObject*>& v) {
    return ObjectCount(v) ? &ObjectFront(v) : 0;
}
__forceinline Graphics::IBaseObject** ObjectEnd(std::vector<Graphics::IBaseObject*>& v) {
    return ObjectCount(v) ? &*(v.end()-1)+1 : 0;
}
#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x00528B00
bool Eclipse::IGraphicsInternal::DestroyRegisteredObjects() {
    Graphics::IBaseObject** it = ObjectBegin(objects);
    while (it != ObjectEnd(objects)) {
        scene58->RemoveObject(*it, false);
        delete *it;
        ++it;
    }
    return true;
}


