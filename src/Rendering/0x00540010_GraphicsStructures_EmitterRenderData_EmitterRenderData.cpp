// Stand-ins for the EmitterRenderData destructor (0x00540010).

namespace Graphics {
void* __cdecl GetSubmitDriver();
}

class SubmitDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C(int v);
};

class RenderObj {
public:
    virtual ~RenderObj();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ~ECDynArray();
};
}

namespace GraphicsStructures {
class EmitterRenderData {
public:
    RenderObj* first;
    int unk4;
    RenderObj* second;
    ECBase::ECDynArray<int> list;
    ~EmitterRenderData();
};
}

// FUNCTION: 0x00540010
GraphicsStructures::EmitterRenderData::~EmitterRenderData() {
    ((SubmitDriver*)Graphics::GetSubmitDriver())->vf6C(unk4);
    if (first) delete first;
    if (second) delete second;
}
