// best attempt, score 4 (0 = match), Claude Opus (subscription): NAME:
// 0x0067A970 std::_Tree<Elem>::const_iterator::operator++ cannot be right
// because it is VC8's const_iterator::_Inc: 0 bytes differ with the real <map>
// (ObjectMap = std::map<unsigned*,FloatyRef*> + defaultKey +0xC + defaultValue
// +0x10; Iterator {const_iterator it; bool valid}; inline reference-returning
// Key/Value accessors and Next), where const_iterator::operator++ is inlined
// under /Ob1 and the call goes to _Inc; ghidra_fixes reads 0x0067A970 as
// returning void, which operator++ (returns *this) does not. Rename it to _Inc
// and this file matches as-is (best.cpp).
#include <map>

struct FloatyRef
{
    int pad[4];
    void *owner;
};

namespace GUI
{
class GUIFloatyLayer
{
  public:
    void RemoveFloaty(unsigned int *floatyId);
};
} // namespace GUI

class ObjectMap
{
  public:
    typedef std::map<unsigned int *, FloatyRef *> Map;
    Map m_map;
    unsigned int *m_defaultKey;
    FloatyRef *m_defaultValue;

    struct Iterator
    {
        Map::const_iterator it;
        bool valid;
    };

    unsigned int *const &Key(const Iterator &i) const
    {
        if (i.valid)
            return i.it->first;
        return m_defaultKey;
    }
    FloatyRef *const &Value(const Iterator &i) const
    {
        if (i.valid)
            return i.it->second;
        return m_defaultValue;
    }
    void Next(Iterator &i) const
    {
        if (i.valid)
        {
            ++i.it;
            if (i.it == m_map.end())
                i.valid = false;
        }
    }

    void EraseAllWithValue(void *owner);
};

// FUNCTION: 0x0063DD70
void ObjectMap::EraseAllWithValue(void *owner)
{
    Iterator i;
    if (m_map.size() != 0)
    {
        i.it = m_map.begin();
        i.valid = true;
        do
        {
            unsigned int *id = Key(i);
            FloatyRef *v = Value(i);
            Next(i);
            if (v && v->owner == owner)
                ((GUI::GUIFloatyLayer *)this)->RemoveFloaty(id);
        } while (i.valid);
    }
}
