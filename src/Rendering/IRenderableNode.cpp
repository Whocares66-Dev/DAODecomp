#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

extern int DAT_00adef14;

namespace Graphics
{

}

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

namespace Umbra
{
class Object
{
public:
    void set(int a, bool b);
};
}

namespace Graphics
{

}

namespace Graphics
{

}

namespace Graphics
{

// Primary-base view used for the thunk: slot 16 is at +0x40.
class RenderableOwner
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual int s16();
};
}

// From src/Rendering/0x00559EF0_Graphics_IRenderableNode_SetVectorParameter.cpp
// FUNCTION: 0x00559EF0
unsigned char Graphics::IRenderableNode::SetVectorParameter(void* name, void* value)
{
    Graphics::MaterialObjectInstance* inst = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (inst != 0) {
        inst->SetParameter(name, value, 0);
        return 1;
    }
    return 0;
}

// From src/Rendering/0x00559F20_Graphics_IRenderableNode_SetVector4ArrayParameter.cpp
// FUNCTION: 0x00559F20
bool Graphics::IRenderableNode::SetVector4ArrayParameter(int name, void* array)
{
    Graphics::MaterialObjectInstance* inst = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (inst != 0) {
        inst->SetVector4ArrayParameter((void*)name, array, false);
        return true;
    }
    return false;
}

// From src/Rendering/0x00559F50_Graphics_IRenderableNode_SetFloatParameter.cpp
// FUNCTION: 0x00559F50
unsigned char Graphics::IRenderableNode::SetFloatParameter(void* name, float value)
{
    Graphics::MaterialObjectInstance* obj = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (obj != 0) {
        obj->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}

// From src/Rendering/0x00533060_Graphics_IRenderableNode_GetUserParamName.cpp
// FUNCTION: 0x00533060
void Graphics::IRenderableNode::GetUserParamName(void* out)
{
    ((ECBase::ECString*)out)->Assign((const wchar_t*)&DAT_00adef14);
}

// From src/Rendering/0x0053AD40_Graphics_IRenderableNode_SyncUmbraProperties.cpp
// FUNCTION: 0x0053AD40
void Graphics::IRenderableNode::SyncUmbraProperties(unsigned int oldFlags)
{
    void** blk = (void**)this->umbraBlock;
    if (blk != 0) {
        Umbra::Object* a = (Umbra::Object*)blk[0];
        Umbra::Object* b = (Umbra::Object*)blk[1];
        unsigned int flags = this->flags;
        if (MaskedFlagsDiffer(0x400, oldFlags, flags) || MaskedFlagsDiffer(0x100, oldFlags, flags)
            || MaskedFlagsDiffer(0x200, oldFlags, flags)) {
            bool v = true;
            if (flags & 0x700) {
                v = false;
            }
            a->set(0, v);
            if (b != 0) {
                b->set(0, v);
            }
        }
        if (*(char*)(blk + 3) != 0) {
            flags = this->flags;
            if (MaskedFlagsDiffer(0x10, oldFlags, flags)) {
                a->set(8, (bool)(~(flags >> 4) & 1));
            }
        }
    }
    this->stamp = -1;
}

// From src/Rendering/0x0053D9A0_Graphics_IRenderableNode_GetOwnerRenderable.cpp
// FUNCTION: 0x0053D9A0
Graphics::IRenderable* Graphics::IRenderableNode::GetOwnerRenderable()
{
    int v = *(int*)((char*)this - 0x2c);
    if (v != 0) {
        return (Graphics::IRenderable*)(v + 4);
    }
    return 0;
}

// From src/Rendering/0x00564950_Graphics_IRenderableNode_GetRoomId.cpp
// FUNCTION: 0x00564950
int Graphics::IRenderableNode::GetRoomId()
{
    return ((RenderableOwner*)((char*)this - 0x180))->s16();
}
