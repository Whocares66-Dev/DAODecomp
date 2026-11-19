namespace GUI {

class GUIMap {
public:
    void BeginMaskRender(bool clear);
    void StampBrush(float* brush);
    void EndMaskRender();
};

}

class IGameRenderOperation {
public:
    virtual ~IGameRenderOperation();
    virtual void Execute() = 0;
    virtual void Restore() = 0;
};

class MinimapRenderOperation : public IGameRenderOperation {
public:
    virtual void Execute();
    virtual void Restore();
    unsigned char pending;
    char pad1[0x20 - 0x5];
    GUI::GUIMap* guiMap;
    char pad2[0x30 - 0x24];
};

// FUNCTION: 0x007C9840
void MinimapRenderOperation::Execute()
{
    if (this->guiMap != 0) {
        this->guiMap->BeginMaskRender(false);
        this->guiMap->StampBrush((float*)&this->pad1[0x10 - 0x5]);
        this->guiMap->EndMaskRender();
    }
    this->pending = 0;
}
