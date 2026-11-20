class GImageInfo {
public:

    void ***unk4;
    char *unk8;
    int unkC;
    int unk10;
    virtual bool FUN_0090D060(int);
};

// Calls the image interface with the stored data and dimensions when both are present.
// FUNCTION: 0x0090D060
bool GImageInfo::FUN_0090D060(int unused)
{
    void ***p = unk4;
    if (p && unk8) {
        typedef bool (__thiscall *Callback)(void *, void *, int, int);
        if (((Callback)(*p)[2])(p, unk8 + 16, unkC, unk10))
            return true;
    }
    return false;
}



