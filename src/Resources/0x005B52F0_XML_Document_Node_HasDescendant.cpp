namespace std { class wstring { public: int pad[7]; ~wstring(); }; }
namespace ECBase { class ECString : public std::wstring { public: bool EqualsNoCase(ECString* other); }; }
void _invalid_parameter_noinfo();
class XML_Document_Node;
namespace std { template<class T> struct vector {
    int unk; T* first; T* last;
    struct iterator {
        T* p; vector* owner;
        bool operator!=(const iterator& other) const { if (owner != other.owner) _invalid_parameter_noinfo(); return p != other.p; }
        T operator*() const { if (!(p < owner->last)) _invalid_parameter_noinfo(); return *p; }
        iterator& operator++() { if (!(p < owner->last)) _invalid_parameter_noinfo(); ++p; return *this; }
    };
    iterator begin() { iterator i = {first, this}; if (i.p > last) _invalid_parameter_noinfo(); return i; }
    iterator end() { iterator i = {last, this}; if (first > i.p) _invalid_parameter_noinfo(); return i; }
};
}
class XML_Document_Node {
public:
    int pad0[0xf]; std::vector<XML_Document_Node*> children;
    ECBase::ECString GetName();
    bool HasDescendant(const void* name);
};
// FUNCTION: 0x005B52F0
bool XML_Document_Node::HasDescendant(const void* name) {
    for (std::vector<XML_Document_Node*>::iterator it = children.begin(); it != children.end(); ++it) {
        bool eq = (*it)->GetName().EqualsNoCase((ECBase::ECString*)name);
        if (eq) return true;
        if ((*it)->HasDescendant(name)) return true;
    }
    return false;
}


