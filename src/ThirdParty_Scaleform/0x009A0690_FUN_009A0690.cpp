struct Holder
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int *unk10;
    void Release();
    void FUN_009A0690(int count);
};
void *__stdcall Alloc(unsigned int size);
// FUNCTION: 0x009A0690
void Holder::FUN_009A0690(int count)
{
    Release();
    int *buffer = (int *)Alloc(count * 4 + 4);
    unk10 = buffer;
    *buffer = count;
}
