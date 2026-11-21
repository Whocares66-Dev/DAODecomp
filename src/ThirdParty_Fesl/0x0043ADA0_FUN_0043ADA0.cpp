struct FeslAlloc {
    void* FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void* allocation, int bytes);
};

struct FeslStorage {
    char* first;
    char* last;
    char* cap;
    FeslAlloc allocator;
};

struct FeslEntry {
    FeslStorage first;
    FeslStorage second;
};

struct OutputIterator {
    FeslEntry* position;
};

struct CopyResult {
    FeslEntry* position;
    CopyResult();
};

struct CopyTag {
    CopyTag() {}
};

CopyResult FUN_00438A30(FeslEntry* first, FeslEntry* last, OutputIterator dest, CopyTag);
FeslEntry* FUN_00438BD0(FeslEntry* first, FeslEntry* last, FeslEntry* dest);

struct FeslVector {
    FeslEntry* begin;
    OutputIterator end;
    FeslEntry* capacityEnd;
    FeslAlloc allocator;

    void FUN_00438ED0(FeslEntry* first, FeslEntry* last);
    void FUN_0043ADA0(FeslEntry* first, FeslEntry* last, void*);
};

// Assigns a range of paired buffer entries, reusing vector storage when the range fits.
// FUNCTION: 0x0043ADA0
void FeslVector::FUN_0043ADA0(FeslEntry* first, FeslEntry* last, void*)
{
    unsigned count = last - first;
    if (count > static_cast<unsigned>(capacityEnd - begin)) {
        FeslEntry* storage = count
            ? static_cast<FeslEntry*>(allocator.FUN_0041CE80(count * sizeof(FeslEntry), 0))
            : 0;
        OutputIterator destination = {storage};
        FUN_00438A30(first, last, destination, CopyTag());
        FUN_00438ED0(begin, end.position);
        if (begin)
            allocator.FUN_0041CEC0(begin, (capacityEnd - begin) * sizeof(FeslEntry));
        begin = storage;
        capacityEnd = storage + count;
        end.position = storage + count;
    } else if (count <= static_cast<unsigned>(end.position - begin)) {
        FeslEntry* newEnd = FUN_00438BD0(first, last, begin);
        FUN_00438ED0(newEnd, end.position);
        end.position = newEnd;
    } else {
        FeslEntry* middle = first + (end.position - begin);
        FUN_00438BD0(first, middle, begin);
        OutputIterator destination = end;
        CopyResult result = FUN_00438A30(middle, last, destination, CopyTag());
        end.position = result.position;
    }
}
