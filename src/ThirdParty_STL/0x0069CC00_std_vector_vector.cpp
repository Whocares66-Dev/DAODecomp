namespace std {
struct wstring { wstring(); wstring(const wstring&); ~wstring(); int pad[7]; };
template <class T> struct vector {
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
 vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
 void _Tidy() throw(); ~vector() { _Tidy(); }
 void resize(unsigned int n, T v);
};
}
namespace Animation { namespace AnimationTreeBuilder {
typedef std::wstring Node;
class NodeVector : public std::vector<Node> { public: NodeVector(unsigned int n); };
// FUNCTION: 0x0069CC00
NodeVector::NodeVector(unsigned int n) { if (n > 0) resize(n, Node()); }
}}
