class GRefCountBaseImpl {
public:
    ~GRefCountBaseImpl();
};

namespace GMemory {
    void __stdcall Free(void* ptr);
}

class GFxGradientData : public GRefCountBaseImpl {
public:
    static int vftable;
    int pad04[5];
    void* data;
    void Destroy();
};

// FUNCTION: 0x009CE240
void GFxGradientData::Destroy() {
    *(int*)this = (int)&GFxGradientData::vftable;
    if (data)
        GMemory::Free(data);
    GRefCountBaseImpl::~GRefCountBaseImpl();
}
