// Candidate for 0x00528FA0 Eclipse::IGraphicsInternal::UnregisterObject. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Core {
public:
    template<class T> void VectorRemoveValue(T& value);
};

namespace Eclipse {
class IGraphicsInternal {
public:
    int unk0;
    Core IGraphicsInternal_data;
    void UnregisterObject(void* obj);
};
}

// FUNCTION: 0x00528FA0
void Eclipse::IGraphicsInternal::UnregisterObject(void* obj)
{
    IGraphicsInternal_data.VectorRemoveValue<void*>(obj);
}
