struct Block
{
    Block* next;
    unsigned size;
};
struct State
{
    Block* first;
    Block* current;
    unsigned short remaining, capacity;
    void* FUN_00946260(unsigned, unsigned, unsigned);
};
struct Entry
{
    unsigned unk0,unk4,unk8,unkC;
    unsigned char unk10;
    char pad11[3];
};
template<class T> struct EntryArray {
    T* items;
    __forceinline T& operator[](unsigned i) const { return items[i]; }
};
struct Result
{
    unsigned char* start;
    unsigned count, empty;
    unsigned short offset;
};
struct Encoder
{
    unsigned unk0,unk4,unk8,unkC,unk10;
    unsigned unk14,unk18;
    EntryArray<Entry> entries;
    unsigned unk20,unk24,count,n2,n1;
    unsigned char width,empty;
    __forceinline void WritePayload(unsigned char* out, unsigned align, unsigned size)
    {
        unsigned char* p=(unsigned char*)((unsigned)(out+align)&~(align-1));
        switch(align)
        {
            case 1: p[0]=unk0;
            p[1]=unk4;
            p[2]=unk8;
            break;
            case 2: ((unsigned short*)p)[0]=unk0;
            ((unsigned short*)p)[1]=unk4;
            ((unsigned short*)p)[2]=unk8;
            break;
            case 4: ((unsigned*)p)[0]=unk0;
            ((unsigned*)p)[1]=unk4;
            ((unsigned*)p)[2]=unk8;
            break;
        }
        align*=3;
        if(size==2)
        {
            unsigned short* q=(unsigned short*)((align+(unsigned)p+1)&~1u);
            if(count>=16) *q++=count;
            *q++=unkC;
            *q++=unk10;
            unsigned short* flag=0, bit=0;
            for(unsigned i=0;i<count;++i,bit<<=1)
            {
                if(!(i&15))
                {
                    flag=q++;
                    *flag=0;
                    bit=1;
                } if(!entries[i].unk10)
                {
                    *q++=entries[i].unk0;
                    *q++=entries[i].unk4;
                    *flag|=bit;
                }
                *q++=entries[i].unk8;
                *q++=entries[i].unkC;
            }
        }   else
        {
            unsigned* q=(unsigned*)((align+(unsigned)p+size-1)&~(size-1));
            if(count>=16) *q++=count;
            *q++=unkC;
            *q++=unk10;
            unsigned* flag=0, bit=0;
            for(unsigned i=0;i<count;++i,bit<<=1)
            {
                if(!(i&31))
                {
                    flag=q++;
                    *flag=0;
                    bit=1;
                } if(!entries[i].unk10)
                {
                    *q++=entries[i].unk0;
                    *q++=entries[i].unk4;
                    *flag|=bit;
                }
                *q++=entries[i].unk8;
                *q++=entries[i].unkC;
            }
        }

    }
    __forceinline void WriteCompactEntry(unsigned char i,unsigned short*& p,unsigned char& mask,unsigned char& bit)
    {
            if(!entries[i].unk10)
            {
                *p++=entries[i].unk0;
                *p++=entries[i].unk4;
                mask|=bit;
            }
            bit<<=1;
            *p++=entries[i].unk8;
            *p++=entries[i].unkC;

    }
    void FUN_00946330(State*, Result*);
};
// Serializes the accumulated entries into a compact block.
// FUNCTION: 0x00946330
void Encoder::FUN_00946330(State* state, Result* result)
{
    unsigned v = unk4 | unk0 | unk8;
    unsigned bits;
    if(v<0x8000)
    {
        if(v<0x80)
        {
            if(v<8)
            {
                if(v<2) bits=v<1?0:1;
                else bits=v<4?2:3;
            } else if(v<0x20) bits=v<0x10?4:5;
            else bits=v<0x40?6:7;
        } else if(v<0x800)
        {
            if(v<0x200) bits=v<0x100?8:9;
            else bits=v<0x400?10:11;
        } else if(v<0x2000) bits=v<0x1000?12:13;
        else bits=v<0x4000?14:15;
    } else if(v<0x800000)
    {
        if(v<0x80000)
        {
            if(v<0x20000) bits=v<0x10000?16:17;
            else bits=v<0x40000?18:19;
        } else if(v<0x200000) bits=v<0x100000?20:21;
        else bits=v<0x400000?22:23;
    } else if(v<0x8000000)
    {
        if(v<0x2000000) bits=v<0x1000000?24:25;
        else bits=v<0x4000000?26:27;
    } else if(v<0x20000000) bits=v<0x10000000?28:29;
    else if(v<0x40000000) bits=30;
    else bits=v<0x80000000?31:32;
    bits=(unsigned char)bits;
    unsigned char* out;
    if(empty)
    {
        out=(unsigned char*)state->FUN_00946260(0,0,0);
        *out=0;
    } else if(bits<=8 && width<=16 && count<=4)
    {
        unsigned char header=((count-1)&3)*2|1, mask=0;
        out=(unsigned char*)state->FUN_00946260((n1+n2*2)*4+4,1,2);
        out[1]=unk0;
        out[2]=unk4;
        out[3]=unk8;
        unsigned short* p=(unsigned short*)((unsigned)(out+5)&~1u);
        *p++=unkC;
        *p++=unk10;
        unsigned char bit=1;
        for(unsigned char i=0;i<count;++i)
        {
            WriteCompactEntry(i,p,mask,bit);
        }
        *out=header|((mask&15)<<3);
    } else
    {
        unsigned align=1;
        unsigned char header;
        if(bits<=8)
        {
            header=2;
        } else if(bits<=16)
        {
            header=4;
            align=2;
        } else
        {
            header=6;
            align=4;
        }
        unsigned extra=0;
        unsigned size;
        if(width<=16 && count<=65535) size=2;
        else
        {
            header|=8;
            size=4;
        }
        if(count<16) header|=(unsigned char)count<<4;
        else extra=size;
        unsigned flags;
        if(width<=16) flags=extra+((count+15)>>4)*2;
        else flags=extra+((count+31)>>5)*4;
        extra=0;
        out=(unsigned char*)state->FUN_00946260(extra+flags+(n1+1+n2*2)*size*2,align,size);
        *out=header;
        WritePayload(out,align,size);
    }
    if(result)
    {
        if(!result->start)
        {
            result->offset=(unsigned short)out-(unsigned short)state->current;
            result->start=out;
        } if(empty) ++result->empty;
        ++result->count;
    }
    n2=0;
    n1=0;
    count=0;
    empty=0;
}
