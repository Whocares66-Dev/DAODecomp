#include <map>
class TokenObserver
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual ~TokenObserver();
};
typedef std::map<unsigned int, TokenObserver *>::_Mybase Tree;
template <> void Tree::_Erase(_Nodeptr);
template <> __declspec(noinline) Tree::const_iterator &Tree::const_iterator::operator++()
{
    _Inc();
    return *this;
}
class GuiMovie
{
  public:
    std::map<unsigned int, TokenObserver *> observersById;
    void DeleteTokenObserversByID();
};
// FUNCTION: 0x00519230
void GuiMovie::DeleteTokenObserversByID()
{
    for (std::map<unsigned int, TokenObserver *>::iterator it = observersById.begin(); it != observersById.end();
         it._Inc())
    {
        delete it->second;
    }
    observersById.clear();
}
