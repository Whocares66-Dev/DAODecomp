struct Target {
    int FUN_00998C40(int value);
};

struct Owner {
    char pad0[0x11c];
    Target* target;
    int FUN_00991610(int value);
};

// FUNCTION: 0x00991610
int Owner::FUN_00991610(int value) {
    if (target)
        return target->FUN_00998C40(value);
    return value;
}
