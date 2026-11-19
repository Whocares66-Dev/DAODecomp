// Candidate for 0x007CA920 ListItemLocation::GetItemCount.

class ListItemLocation {
public:
    int pad0[2];   // +0x00..+0x07 (vptr, ownerId)
    int unk8;      // +0x08 ECDynArray
    void* itemsBegin;  // +0x0C
    void* itemsEnd;    // +0x10
    int GetItemCount();
};

// FUNCTION: 0x007CA920
int ListItemLocation::GetItemCount()
{
    if (itemsBegin == 0) {
        return 0;
    }
    return ((int)itemsEnd - (int)itemsBegin) >> 2;
}
