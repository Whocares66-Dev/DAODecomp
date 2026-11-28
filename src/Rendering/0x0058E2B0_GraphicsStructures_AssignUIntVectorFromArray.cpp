namespace std
{
template <class T> struct vector
{
    void assign(unsigned int *first, unsigned int *last, unsigned int *again);
};
} // namespace std

class GraphicsStructures
{
  public:
    void AssignUIntVectorFromArray(unsigned int *array, unsigned int count);
};

// FUNCTION: 0x0058E2B0
void GraphicsStructures::AssignUIntVectorFromArray(unsigned int *array, unsigned int count)
{
    if (array != 0)
    {
        reinterpret_cast<std::vector<unsigned int> *>(this)->assign(array, array + count,
                                                                    (unsigned int *volatile &)array);
    }
}
