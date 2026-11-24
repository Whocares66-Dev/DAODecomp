// The message-receiver base of a placeable sits at +0x18: Clone is entered with that base's address (no this adjustor)
// and answers the clone's base address, so it is written on that base's view.
class CCPlaceable {
public:
    void* CloneObject();
    void* Clone();
};

// FUNCTION: 0x007528C0
void* CCPlaceable::Clone()
{
    void* p = CloneObject();
    if (p != 0)
        return (char*)p + 0x18;
    return 0;
}
