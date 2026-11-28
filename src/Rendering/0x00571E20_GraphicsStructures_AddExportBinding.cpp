extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *begin;
    T *end;
    T *cap;
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return begin[i];
    }
    void reserve(unsigned int n);
    void resize(unsigned int n);
    __forceinline unsigned int size() const
    {
        return !begin ? 0 : end - begin;
    }
    __forceinline unsigned int capacity() const
    {
        return !begin ? 0 : cap - begin;
    }
};
} // namespace std

namespace ECBase
{
template <class T> struct ECDynArray
{
    std::vector<T> values;
    static T s_default;
};
} // namespace ECBase

namespace GraphicsStructures
{
struct Object
{
    struct ExportCopy
    {
        unsigned char size;
        void *source;
        void *destination;
    };
    char pad0[0x1e4];
    ECBase::ECDynArray<ExportCopy> exportCopies;
};

// FUNCTION: 0x00571E20
void __stdcall AddExportBinding(Object *owner, void *source, void *destination, unsigned char size)
{
    typedef Object::ExportCopy ExportCopy;
    std::vector<ExportCopy> *v = &owner->exportCopies.values;
    unsigned count = owner->exportCopies.values.size();
    unsigned capacity = v->capacity();
    if (count == capacity)
        v->reserve(count + 4);
    v->resize(count + 1);
    ExportCopy *copy;
    if (v->begin && count < v->size())
        copy = &(*v)[count];
    else
        copy = &ECBase::ECDynArray<ExportCopy>::s_default;
    copy->size = size;
    copy->source = source;
    copy->destination = destination;
}
} // namespace GraphicsStructures
