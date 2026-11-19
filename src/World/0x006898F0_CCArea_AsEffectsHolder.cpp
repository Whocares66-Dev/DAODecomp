class CCArea {
public:
    int pad0[0xCC / 4];
    void* effectsHolderVptr;
    void* AsEffectsHolder();
};

// FUNCTION: 0x006898F0
void* CCArea::AsEffectsHolder()
{
    if (this != 0) {
        return &this->effectsHolderVptr;
    }
    return 0;
}
