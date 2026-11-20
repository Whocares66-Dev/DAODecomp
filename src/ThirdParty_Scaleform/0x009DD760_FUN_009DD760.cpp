struct Item;
struct Owner {
    int pad0[11];
    int* listA;
    int count;
    int pad38[6];
    int* listB;
    int* FUN_009DD2C0(int* source, int start, int length);
    void FUN_009DD760(Item* item, int offset);
};

struct Item {
    int pad0[2];
    int unk08;
    int unk0C;
    int unk10;
    int pad14[3];
    short pad20;
    unsigned short start;
    unsigned short end;
};


// Splits a range and links the resulting item into two lists.
// FUNCTION: 0x009DD760
void Owner::FUN_009DD760(Item* item, int offset) {
    int* result = FUN_009DD2C0((int*)*(int*)((char*)item + 0x1c),
                              item->start + offset, item->end - offset);
    item->end = (short)offset;
    *(short*)(*(int*)((char*)item + 8) + 0x1c) = offset;
    int** anchor = (int**)((char*)this + 0x2c);
    result[1] = (int)anchor[1];
    result[0] = (int)anchor;
    *anchor[1] = (int)result;
    anchor[1] = (int*)result;
    *(int*)((char*)this + 0x34) += 1;
    int* next = *(int**)((char*)item + 0x10);
    result[3] = (int)item;
    result[4] = (int)next;
    next[3] = (int)result;
    *(int**)((char*)item + 0x10) = result;
    int** anchorB = (int**)((char*)this + 0x38);
    result[6] = (int)anchorB[6];
    result[5] = (int)anchorB;
    *(int**)((char*)anchorB[6] + 0x14) = result;
    anchorB[6] = result;
}


