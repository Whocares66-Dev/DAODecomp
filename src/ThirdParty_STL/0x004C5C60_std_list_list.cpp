namespace std
{
template <class T> class list
{
  public:
    int unk0;
    void *head;
    int unk8;
    int size;
    static void *_Buynode();
    list(int count) : head(_Buynode()), unk8(0), size(count)
    {
    }
};
} // namespace std
// FUNCTION: 0x004C5C60 std::list<void *>::list
template class std::list<void *>;
