namespace Core {
class Core {
public:
    void GetVectorRange(int** outBegin, int** outEnd);
};
}

namespace EC {
class CExteriorChunk {
public:
    int pad0[0x340 / 4];
    Core::Core vectorRange;   // +0x340
    bool IsLoadPending();
};
}

// FUNCTION: 0x005CD2D0
bool EC::CExteriorChunk::IsLoadPending()
{
    int* begin;
    int* end;
    vectorRange.GetVectorRange(&begin, &end);
    int* it = begin;
    while (it != end) {
        if (((int*)*it)[0x2ec / 4] != 0) {
            return true;
        }
        it++;
    }
    return false;
}
