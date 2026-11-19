class CCCreature {
public:
    void HandleEquipAnimationEvent(unsigned int eventId);
    bool OnEquipAnimationEvent(void* event);
};

// FUNCTION: 0x006AAC00
bool CCCreature::OnEquipAnimationEvent(void* event)
{
    HandleEquipAnimationEvent(*(unsigned int*)event);
    return true;
}
