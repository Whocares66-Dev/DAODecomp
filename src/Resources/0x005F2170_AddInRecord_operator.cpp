struct AddInRecord {
    int pad[7];
    bool UidEqualsNoCase(void* other);
    int pad1[(0x154 - 0x1c) / 4];
    int sortKey;
    int pad2[(0x2a4 - 0x158) / 4];
    ~AddInRecord();
};

// FUNCTION: 0x005F2170
bool __stdcall operator<(AddInRecord a, AddInRecord b)
{
    return a.sortKey < b.sortKey;
}
