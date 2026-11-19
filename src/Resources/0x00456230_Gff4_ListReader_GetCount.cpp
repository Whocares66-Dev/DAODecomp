namespace Gff4 {
class ListReader {
public:
    unsigned int GetCount();
    unsigned int* first;
};
}

// FUNCTION: 0x00456230
unsigned int Gff4::ListReader::GetCount()
{
    if (first != 0) {
        return *first;
    }
    return 0;
}
