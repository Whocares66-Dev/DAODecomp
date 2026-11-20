struct Entry;
struct Record;
struct PageTable {
    unsigned count, pageCount, capacity;
    void** pages;
    unsigned growBy;
    void FUN_009E1890(unsigned index);
    void FUN_009E4A80(unsigned index);
    __forceinline void AppendEntry(const Entry& value);
    __forceinline void AppendRecord(const Record& value);
};
struct Point { float x,y; };
struct Entry { unsigned a,b; float slope; Entry* next; };
struct Record {
    Entry* first;
    float x,y,z;
    int step,arg4,arg5;
    unsigned unk1C,unk20,unk24,unk28,unk2C;
    int unk30;
    unsigned unk34;
};
struct Grid {
    int pad0[15];
    Point** pointPages;
    int pad40[6];
    PageTable entries;
    PageTable records;
    void FUN_009E6000(unsigned start,unsigned count,int step,int arg4,int arg5);
};
__forceinline void PageTable::AppendEntry(const Entry& value) {
    unsigned index=count>>10;
    if(index>=pageCount) FUN_009E1890(index);
    ((Entry*)pages[index])[count&0x3ff]=value;
    ++count;
}
__forceinline void PageTable::AppendRecord(const Record& value) {
    unsigned index=count>>6;
    if(index>=pageCount) FUN_009E4A80(index);
    ((Record*)pages[index])[count&0x3f]=value;
    ++count;
}
// Builds a linked sequence of entries and appends a record.
// FUNCTION: 0x009E6000
void Grid::FUN_009E6000(unsigned start,unsigned count,int step,int arg4,int arg5) {
    unsigned oldCount=entries.count;
    unsigned local=0;
    if(count>0) {
        do {
            unsigned previous=start;
            start+=step;
            Point* first=&pointPages[previous>>10][previous&0x3ff];
            Point* second=&pointPages[start>>10][start&0x3ff];
            Entry valueEntry;
            valueEntry.a=previous; valueEntry.b=start; valueEntry.slope=(second->x-first->x)/(second->y-first->y); valueEntry.next=0;
            entries.AppendEntry(valueEntry);
            if(local!=0) {
                unsigned a=entries.count-1,b=entries.count-2;
                ((Entry*)entries.pages[b>>10])[b&0x3ff].next=&((Entry*)entries.pages[a>>10])[a&0x3ff];
            }

            ++local;
        } while(local<count);
    }
    Record value;
    value.x=0.0; value.z=0.0; value.y=0.0;
    value.first=&((Entry*)entries.pages[oldCount>>10])[oldCount&0x3ff];
    value.step=step; value.arg4=arg4; value.arg5=arg5;
    value.unk1C=0; value.unk20=0; value.unk24=0; value.unk28=0; value.unk2C=0; value.unk34=0; value.unk30=-1;
    records.AppendRecord(value);
}
