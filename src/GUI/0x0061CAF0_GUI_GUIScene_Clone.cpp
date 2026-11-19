// Candidate for 0x0061CAF0 GUI::GUIScene::Clone.

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0[(0x28 - 0x4) / 4];
};
}

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
    int pad0[(0xC0 - 0x28) / 4];
    GUIScene(const GUIScene& other);
};
}

// FUNCTION: 0x0061CAF0
void* GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}
