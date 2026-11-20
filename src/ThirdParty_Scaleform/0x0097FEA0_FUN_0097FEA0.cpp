int strncmp(const char*, const char*, unsigned int);
struct CompareData { const char* text; int unk4; unsigned int length; };
struct CompareRecord { const char* text; int unk4; unsigned int unk8; int unkC; int unk10; unsigned int length; };
// FUNCTION: 0x0097FEA0
bool FUN_0097FEA0(const CompareRecord* a, const CompareData* b)
{
    if (a->length != b->length)
        return false;
    return strncmp(a->text, b->text, b->length) == 0;
}

