namespace Gff4 {
class ListReader {
public:
    int* unk0;
    int unk4;
    int IsValid();
};
}

// FUNCTION: 0x00587D30
int Gff4::ListReader::IsValid()
{
    if (unk0 != 0 && unk4 != -1) {
        return 1;
    }
    return 0;
}
