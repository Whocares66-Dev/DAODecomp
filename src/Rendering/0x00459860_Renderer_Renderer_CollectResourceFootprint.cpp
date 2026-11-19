namespace Renderer {

class Obj {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void Unk2(int arg);
};

class Stub {
public:
    int unk0;
    Obj* GetDword_0x0();
};

class Renderer {
public:
    int pad0[5];
    Stub r14;
    int pad1[2];
    Stub r20;
    void CollectResourceFootprint(int arg);
};

}

// FUNCTION: 0x00459860
void Renderer::Renderer::CollectResourceFootprint(int arg)
{
    if (r14.unk0 != 0) {
        r14.GetDword_0x0()->Unk2(arg);
    }
    if (r20.unk0 != 0) {
        r20.GetDword_0x0()->Unk2(arg);
    }
}
