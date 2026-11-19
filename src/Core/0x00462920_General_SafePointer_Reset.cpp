namespace General {

class SafePointerList {
public:
    void RemoveReference(void* ref, unsigned char weak);
};

class SafePointer {
public:
    int unk0;
    int unk4;
    void Reset();
};

}

// FUNCTION: 0x00462920
void General::SafePointer::Reset()
{
    if (unk0 != 0) {
        ((General::SafePointerList*)unk0)->RemoveReference(this, (unsigned char)unk4);
    }
    unk0 = 0;
}
