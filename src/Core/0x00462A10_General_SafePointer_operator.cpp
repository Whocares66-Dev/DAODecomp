namespace General {

class SafePointerList {
public:
    void RemoveReference(void* ref, unsigned char weak);
    void AddReference(void* ref, unsigned char weak);
};

class SafePointer {
public:
    int unk0;
    unsigned char unk4;
    SafePointer& operator=(const SafePointer& source);
};

}

// FUNCTION: 0x00462A10
General::SafePointer& General::SafePointer::operator=(const SafePointer& source)
{
    if (&source != this) {
        if (unk0 != 0) {
            ((SafePointerList*)unk0)->RemoveReference(this, unk4);
        }
        unk4 = source.unk4;
        void* target = (void*)source.unk0;
        unk0 = (int)target;
        if (target != 0) {
            ((SafePointerList*)target)->AddReference(this, unk4);
        }
    }
    return *this;
}
