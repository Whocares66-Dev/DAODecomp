// Candidate for 0x00750EC0 CCObject::GetItemContainer.

class CCObject {
public:
    int pad0[0x110];
    int itemContainer;
    void* GetItemContainer();
};

// FUNCTION: 0x00750EC0
void* CCObject::GetItemContainer()
{
    if (this != 0) {
        return &this->itemContainer;
    }
    return 0;
}
