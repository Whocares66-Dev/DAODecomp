class ItemFilter {
public:
    int IsCraftingItem(int);
};

class ItemFilterCrafting {
public:
    int Accept(int a0);
};
// FUNCTION: 0x0080E110
int ItemFilterCrafting::Accept(int a0)
{
    return ((ItemFilter*)this)->IsCraftingItem(a0);
}
