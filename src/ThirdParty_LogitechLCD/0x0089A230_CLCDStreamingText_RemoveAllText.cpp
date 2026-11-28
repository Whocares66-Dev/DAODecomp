extern "C" void __cdecl _invalid_parameter_noinfo();
class CLCDText
{
  public:
    virtual ~CLCDText();
};
namespace std
{
template <class T> class list
{
  public:
    struct node
    {
        node *next;
        node *prev;
        T value;
    };
    struct iterator
    {
        list *owner;
        node *ptr;
        bool operator!=(const iterator &other) const
        {
            if (owner != other.owner)
                _invalid_parameter_noinfo();
            return ptr != other.ptr;
        }
        T &operator*() const
        {
            if (ptr == owner->head)
                _invalid_parameter_noinfo();
            return ptr->value;
        }
        iterator &operator++()
        {
            if (ptr == owner->head)
                _invalid_parameter_noinfo();
            ptr = ptr->next;
            return *this;
        }
    };
    int unk0;
    node *head;
    int count;
    iterator begin()
    {
        iterator i = {this, head->next};
        return i;
    }
    iterator end()
    {
        iterator i = {this, head};
        return i;
    }
    iterator erase(iterator first, iterator last);
};
} // namespace std
class CLCDStreamingText
{
  public:
    char pad0[0x34];
    std::list<CLCDText *> text;
    void RemoveAllText();
};
// FUNCTION: 0x0089A230
void CLCDStreamingText::RemoveAllText()
{
    std::list<CLCDText *>::iterator i = text.begin();
    while (i != text.end())
    {
        delete *i;
        ++i;
    }
    text.erase(text.begin(), text.end());
}
