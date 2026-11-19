namespace Gff4 {
struct Field {
    unsigned int unk0;
    unsigned short type;
    unsigned short unk6;
    unsigned int offset;
};

struct StructReader {
    void* a;
    unsigned int b;
    unsigned int c;
    char* d;
    StructReader GetStructField(Field* field);
};
}

// FUNCTION: 0x004D5310
Gff4::StructReader Gff4::StructReader::GetStructField(Field* field)
{
    StructReader res;
    if (field == 0) {
        res.a = 0;
        res.b = 0;
        res.d = 0;
        return res;
    }
    res.a = a;
    res.b = b;
    res.c = field->type;
    res.d = d + field->offset;
    if (res.d > (char*)res.a + res.b || res.d <= (char*)res.a) {
        res.a = 0;
        res.b = 0;
        res.d = 0;
    }
    return res;
}
