// Candidate for 0x00583CB0
// GraphicsStructures::Array<GraphicsStructures::MeshParticle>::SetSize.

void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void (*dtor)(void *));
namespace Stub
{
void NoOp(void *p);
}

namespace GraphicsStructures
{
class Array
{
  public:
    int *data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
    void SetSize(unsigned int n);
};
} // namespace GraphicsStructures

// FUNCTION: 0x00583CB0
void GraphicsStructures::Array::SetSize(unsigned int n)
{
    if (n == 0)
    {
        if (data != 0)
        {
            char *hdr = (char *)data - 0x10;
            __ehvec_dtor(data, 0x60, ((int *)hdr)[0], Stub::NoOp);
            operator delete(hdr);
            data = 0;
            capacity = 0;
        }
    }
    else if (n > capacity)
    {
        SetCapacity(n);
    }
    size = n;
}
