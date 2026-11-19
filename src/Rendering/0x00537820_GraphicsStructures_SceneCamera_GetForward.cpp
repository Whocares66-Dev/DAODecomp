namespace GraphicsStructures {
struct InnerCamera {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void* GetForward(void* out);
};

class SceneCamera {
public:
    void* GetForward(void* out);
private:
    int pad0;
public:
    struct Data {
        InnerCamera* innerCamera;
    } SceneCamera_data;
};
}

// FUNCTION: 0x00537820
void* GraphicsStructures::SceneCamera::GetForward(void* out)
{
    return this->SceneCamera_data.innerCamera->GetForward(out);
}
