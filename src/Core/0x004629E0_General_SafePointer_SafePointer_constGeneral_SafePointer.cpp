namespace General {

class SafePointerList {
public:
    void AddReference(void* ref, unsigned char weak);
};

class SafePointer {
public:
    int unk0;
    unsigned char unk4;
    SafePointer(const SafePointer& source);
};

}

// FUNCTION: 0x004629E0
General::SafePointer::SafePointer(const SafePointer& source)
{
    if (this != &source) {
        unk4 = source.unk4;
        void* target = (void*)source.unk0;
        unk0 = (int)target;
        if (target != 0) {
            ((General::SafePointerList*)target)->AddReference(this, unk4);
        }
    }
}
