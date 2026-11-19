namespace General {

class SafePointerList {
public:
    void AddReference(void* ref, unsigned char weak);
};

class SafePointer {
public:
    int unk0;
    unsigned char unk4;
    SafePointer(void* target);
};

}

// FUNCTION: 0x00462CC0
General::SafePointer::SafePointer(void* target)
{
    unk0 = (int)target;
    unk4 = 0;
    if (target != 0) {
        ((General::SafePointerList*)target)->AddReference(this, 0);
    }
}
