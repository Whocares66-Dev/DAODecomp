namespace SpeedTree
{
struct FartherFromPoint
{
    float x;
    float y;
    float z;
    int pad;
    FartherFromPoint()
    {
    }
    FartherFromPoint(const FartherFromPoint &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};

class SpeedTree
{
  public:
    void SortInstancesFarToNear(float *point);

  private:
    int unk0;
    void *first;
    void *last;
};
} // namespace SpeedTree

namespace std
{
void __cdecl _Sort(void *first, void *last, int ideal, SpeedTree::FartherFromPoint pred);
}

void __cdecl _invalid_parameter_noinfo();

namespace SpeedTree
{
// FUNCTION: 0x005338B0
void SpeedTree::SortInstancesFarToNear(float *point)
{
    FartherFromPoint p;
    p.x = point[0];
    p.y = point[1];
    p.z = point[2];
    void *l = last;
    if (first > l)
    {
        _invalid_parameter_noinfo();
    }
    void *f = first;
    if (f > last)
    {
        _invalid_parameter_noinfo();
    }
    std::_Sort(f, l, ((int)l - (int)f) >> 2, p);
}
} // namespace SpeedTree
