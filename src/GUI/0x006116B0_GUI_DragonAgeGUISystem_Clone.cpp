namespace GUI {
class DragonAgeGUISystem {
public:
    DragonAgeGUISystem(const DragonAgeGUISystem& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    int pad0[0x9D];
};
}

// FUNCTION: 0x006116B0
void* GUI::DragonAgeGUISystem::Clone()
{
    return new DragonAgeGUISystem(*this);
}
