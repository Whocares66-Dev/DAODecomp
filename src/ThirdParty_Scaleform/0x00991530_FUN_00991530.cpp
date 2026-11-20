struct Entry { int pad[5]; int key; int pad2[4]; };
struct FUN_009DBEF0_t { Entry* entries; unsigned count; int pad[4]; unsigned char flag18, flag19; void* Find(int key); int AddEntry(Entry*); };
struct Holder { int pad[7]; FUN_009DBEF0_t* object; };
struct AddArg { int zero0, zero1, minus1a, zero3, zero4, max, color, minus1b, unused; char tag; };
// Finds or adds the entry with the maximum key.
// FUNCTION: 0x00991530
int __fastcall FUN_00991530(Holder* self)
{
    if (self->object == 0) return 0;
    int result = (int)self->object->Find(0x7fffffff);
    if (result == 0) {
        AddArg arg;
        arg.minus1a = -1;
        arg.minus1b = -1;
        arg.zero3 = 0;
        arg.zero4 = 0;
        arg.zero0 = 0;
        arg.zero1 = 0;
        arg.max = 0x7fffffff;
        arg.color = (int)0xff000000;
        arg.tag = 0x18;
        result = self->object->AddEntry((Entry*)&arg);
    }
    return result;
}


