namespace GUI {

class ScaleformManager {
public:
    void UpdateAllLayouts();
    void Update(float a, float b, int c);
    void DeliverAllTokens(int paused);
};

class GUISystem {
public:
    bool HasViewportChanged();
    int pad0[0x7c / 4];
    bool guiVisible;
    char pad1[0x120 - 0x7c - 1];
    ScaleformManager* scaleformManager;
    void Update(float a, float b, int c);
};

}

class MessageRegistry {
public:
    static MessageRegistry* Get();
    void DeliverPosted();
};

// FUNCTION: 0x00523B80
void GUI::GUISystem::Update(float a, float b, int c)
{
    if (guiVisible && scaleformManager != 0) {
        if (HasViewportChanged()) {
            scaleformManager->UpdateAllLayouts();
        }
        scaleformManager->Update(a, b, c);
    }
    MessageRegistry* reg = MessageRegistry::Get();
    reg->DeliverPosted();
    if (guiVisible && scaleformManager != 0) {
        scaleformManager->DeliverAllTokens(c);
    }
}
