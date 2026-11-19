class AnimModelLods {
public:
    bool HasAnyLodSlot();
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool HasAnyLodSlot();
};

// FUNCTION: 0x00A5CB20
bool AnimBase::HasAnyLodSlot()
{
    bool r = false;
    if (modelLods)
        r = modelLods->HasAnyLodSlot();
    return r;
}
