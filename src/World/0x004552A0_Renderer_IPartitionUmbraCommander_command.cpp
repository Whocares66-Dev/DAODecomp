extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// best attempt, score 18 (0 = match), GPT-6.1 Terra (Codex): Score 18, 370 bytes, references correct; EBX and EDI swapped at +0x23, +0x6d, +0x102, +0x13c, +0x145, +0x152 and +0x154. Typed virtual methods and buffer size fixed previous 62 score. Tried inherited Commander, reordered cases, early returns, direct expressions, local declaration and pointer qualifiers, volatile fields, noalias and restrict; none fixed allocation. Suspect compiler register allocation or original source context.
// Candidate for 0x004552A0 Renderer::IPartitionUmbraCommander::command.

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    Vector3();
};

struct __declspec(align(16)) Vector4 {
    float x, y, z, w;
};

namespace Graphics {
class IBaseObject {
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
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned GetFlags();
};
class IRenderableNode {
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
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual char* GetOwnerRenderable();
};
}
struct UserPointer {
    Graphics::IRenderableNode* node;
    Graphics::IBaseObject* object;
};

namespace Umbra {
class Commander {
public:
    virtual ~Commander();
    virtual void command(unsigned int);
    int unk4;
    class Instance {
    public:
        UserPointer* getUserPointer();
    };
    Instance* getInstance();
    char* getTextMessage();
    void getLine3D(Vector3* a, Vector3* b, Vector4* c);
};
}

extern void* g_pUmbraRenderer;

namespace Renderer {
class IPartitionUmbraCommander : public Umbra::Commander {
public:
    virtual ~IPartitionUmbraCommander();
    virtual void command(unsigned int command);
    void MarkObjectInPartition(Graphics::IBaseObject* object);
    void MarkNodeInPartition(Graphics::IRenderableNode* node, Graphics::IBaseObject* bounds);
};

}
extern "C" size_t mbstowcs(wchar_t* dst, const char* src, size_t n);

// FUNCTION: 0x004552A0
void Renderer::IPartitionUmbraCommander::command(unsigned int command)
{
    Umbra::Commander* cmd = this;
    switch (command) {
    case 0x30: {
        Umbra::Commander::Instance* inst = cmd->getInstance();
        UserPointer* up = inst->getUserPointer();
        if (up->object != 0) {
            unsigned flags = up->object->GetFlags();
        _ReadWriteBarrier();
            if ((flags & 0x100) != 0) {
                Graphics::IBaseObject* o1 = up->object;
                MarkObjectInPartition(o1);
                return;
            }
        }
        if (up->node != 0) {
            char* p = up->node->GetOwnerRenderable();
            if (p != 0) {
                char* o = p - 4;
                if (o != 0) {
                    Graphics::IBaseObject* bounds = (Graphics::IBaseObject*)(o + 8);
                    unsigned flags = bounds->GetFlags();
                    if ((flags & 0x10000) != 0) {
                        MarkNodeInPartition(up->node, bounds);
                    }
                }
            }
        }
        return;
    }
    case 0x60: {
        char* src = cmd->getTextMessage();
        wchar_t buf[254];
        mbstowcs(buf, src, 0xff);
        return;
    }
    case 0x62: {
        Vector3 pts[2];
        Vector4 v4;
        v4.x = 0.0f;
        v4.y = 0.0f;
        v4.z = 0.0f;
        v4.w = 0.0f;
        cmd->getLine3D(pts, pts + 1, &v4);
        void* r = g_pUmbraRenderer;
        void** vt = *(void***)r;
        ((void (__thiscall*)(void*, Vector3*, Vector3*, Vector4*))vt[10])(r, pts, pts + 1, &v4);
        return;
    }
    }
}


