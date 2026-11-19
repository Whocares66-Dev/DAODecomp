namespace General {

class SafePointerList {
public:
    int ReleaseStrongReference();
};

class SafePointer {
public:
    int unk0;
    unsigned char unk4;
    void MakeWeak();
};

}

// FUNCTION: 0x0046A5E0
void General::SafePointer::MakeWeak()
{
    if (unk4 == 0) {
        unk4 = 1;
        if (unk0 != 0) {
            ((General::SafePointerList*)unk0)->ReleaseStrongReference();
        }
    }
}
