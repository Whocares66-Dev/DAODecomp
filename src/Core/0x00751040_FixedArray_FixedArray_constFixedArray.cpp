// Candidate for 0x00751040 FixedArray<unsigned int>::FixedArray(const
// FixedArray<unsigned int>&). Check: python tools/daocheck.py <this file>

struct FixedArray
{
    FixedArray(const FixedArray &source);
    void Copy(void *source, unsigned int count);
    unsigned int *_Data;
    unsigned int _Count;
};

// FUNCTION: 0x00751040
FixedArray::FixedArray(const FixedArray &source)
{
    _Data = 0;
    _Count = 0;
    Copy((void *)&source, source._Count);
}
