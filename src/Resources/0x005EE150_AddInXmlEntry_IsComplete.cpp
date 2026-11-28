struct String
{
    int pad[8];
    int WideToLongSigned();
};

struct AddInXmlEntry
{
    int pad0[17];
    int unk44;
    int pad1[78];
    String unk180;
    int unk1A0;
    bool IsComplete();
};

// FUNCTION: 0x005EE150
bool AddInXmlEntry::IsComplete()
{
    if (unk44 != 0)
    {
        int r = unk180.WideToLongSigned();
        if (r != -1 && unk1A0 != -1)
        {
            return true;
        }
    }
    return false;
}
