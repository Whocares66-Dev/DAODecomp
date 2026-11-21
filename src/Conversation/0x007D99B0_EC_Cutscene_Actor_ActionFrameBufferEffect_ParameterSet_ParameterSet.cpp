#include <string.h>
__forceinline void IgnoreBuffer(char* p) {}
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { void *unk0,*unk4,*unk8,*unkC,*unk10,*unk14; }; }}}}
namespace std {
struct wstring { char pad[28]; wstring(); ~wstring(); };
template<class K,class V> struct _Tmap_traits {};
template<class Traits> struct _Tree {
 struct Node { Node* left; Node* parent; Node* right; int pad[13]; unsigned char color; unsigned char nil; };
 int unk0; Node* head; unsigned size;
 Node* _Buynode();
 _Tree() { head=_Buynode(); head->nil=1; head->parent=head; head->left=head; head->right=head; size=0; }
 ~_Tree();
};
}
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {

class ParameterSet : public std::_Tree<std::_Tmap_traits<std::wstring,ParameterValue> > {
public:
 std::wstring name;
 ParameterValue value;
 ParameterSet(ParameterValue p);
};
// FUNCTION: 0x007D99B0
ParameterSet::ParameterSet(ParameterValue p)
{ void* fields[6] = {p.unk0,p.unk4,p.unk8,p.unkC,p.unk10,p.unk14}; char buffer[24]; memcpy(buffer,fields,24); memcpy(&value,buffer,24); }
}}}}
