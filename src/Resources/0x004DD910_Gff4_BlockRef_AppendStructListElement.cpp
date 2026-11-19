namespace Gff4 {

class BlockRef {
public:
    unsigned int GetListCount();
    void ResizeList(unsigned int count);
    void* GetStructListElement(void* out, unsigned int index);
    void* AppendStructListElement(void* outRef);
};

}

// FUNCTION: 0x004DD910
void* Gff4::BlockRef::AppendStructListElement(void* outRef)
{
    unsigned int n = GetListCount();
    n = n + 1;
    ResizeList(n);
    GetStructListElement(outRef, n);
    return outRef;
}
