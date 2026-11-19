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
    SafePointer& operator=(void* light);
};

}

// FUNCTION: 0x00462CE0
General::SafePointer& General::SafePointer::operator=(void* light)
{
    if (unk0 != 0) {
        ((General::SafePointerList*)unk0)->RemoveReference(this, unk4);
    }
    unk0 = (int)light;
    unk4 = 0;
    if (light != 0) {
        ((General::SafePointerList*)light)->AddReference(this, 0);
    }
    return *this;
}
