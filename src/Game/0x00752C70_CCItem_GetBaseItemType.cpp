class CCItem {
public:
    char pad0[0x6e0];
    int unk6E0;
    int GetBaseItemType();
};
// FUNCTION: 0x00752C70
int CCItem::GetBaseItemType()
{
    return unk6E0;
}
