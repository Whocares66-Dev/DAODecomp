namespace std
{
struct SortElem
{
    int a;
    int b;
    int c;
};
} // namespace std

void __cdecl _invalid_parameter_noinfo();
void __cdecl _Sort(std::SortElem *first, std::SortElem *last, int depth, int pred);

namespace GraphicsStructures
{

class SortVectorHost
{
  public:
    int unk0;
    std::SortElem *first;
    std::SortElem *last;
    void SortVector(unsigned char *pred);
};

// FUNCTION: 0x00567A50
void SortVectorHost::SortVector(unsigned char *pred)
{
    std::SortElem *lastP;
    std::SortElem *firstP;

    lastP = last;
    if (first > lastP)
    {
        _invalid_parameter_noinfo();
    }
    firstP = first;
    if (firstP > last)
    {
        _invalid_parameter_noinfo();
    }
    unsigned char c = *pred;
    *(unsigned char *)&pred = c;
    _Sort(firstP, lastP, lastP - firstP, (int)pred);
}

} // namespace GraphicsStructures
