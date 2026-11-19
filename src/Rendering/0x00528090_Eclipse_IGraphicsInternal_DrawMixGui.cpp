namespace Stub {
class Holder {
public:
    void* GetDword_0x0(int);
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Renderer {
void* __stdcall GetViewState(int);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xbc];
    void* objBC;
    char pad1[0x104 - 0xc0];
    void* objD;
    void* objE;

    void DrawMixGui(void* arg);
};
}

typedef void (__thiscall *VFnA)(void* self, void* a);
typedef void (__thiscall *VFnB)(void* self, void* a, void* b);

// FUNCTION: 0x00528090
void Eclipse::IGraphicsInternal::DrawMixGui(void* arg)
{
    void** vt = *(void***)objBC;
    void* h = ((Stub::Holder*)arg)->GetDword_0x0(0);
    void* v = ((SmartData::Attribute*)h)->Get();
    ((VFnA)vt[0x11c / 4])(objBC, v);

    void** vt2 = *(void***)objD;
    void* vs = Renderer::GetViewState(1);
    ((VFnB)vt2[8 / 4])(objD, objE, vs);

    vt = *(void***)objBC;
    ((VFnB)vt[0x11c / 4])(objBC, 0, 0);
}
