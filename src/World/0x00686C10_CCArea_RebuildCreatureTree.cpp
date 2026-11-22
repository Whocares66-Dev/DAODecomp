#include "KDCreatureNode.h"
// The list header carries a legacy node layout alongside the node class header.
#define KDCreatureNode KDCreatureNodeLayout
#include "KDCreatureList.h"
#undef KDCreatureNode
extern "C" void __cdecl _invalid_parameter_noinfo();
class CCParty {};
class CCCreature { public: char pad[0x41c]; int unk41C; };
class CClientExoApp { public: CCParty* GetParty(); CCCreature* GetCreatureById(unsigned int); };
extern CClientExoApp* g_clientExoApp;
namespace std {
template<class T> struct vector {
 int pad; T* first; T* last; T* end; static T s_default;
 void push_back(const T&);
 __forceinline void append(T value) { ((vector<unsigned>*)this)->push_back((unsigned)value); }
 __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
 __forceinline T* begin() { T* p=first; if(p>last) _invalid_parameter_noinfo(); return p; }
 __forceinline T* finish() { T* p=last; if(first>p) _invalid_parameter_noinfo(); return p; }
 __forceinline T& checked(unsigned i) { if(!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
 __forceinline T& operator[](unsigned i) { if(first == 0 || i>=size()) return s_default; return checked(i); }
 __forceinline T* data() { if(first == 0 || size() == 0) return 0; T* p=begin(); if(p>=last) _invalid_parameter_noinfo(); return p; }
};
}
namespace ECBase { template<class T> struct ECDynArray : std::vector<T> { void Clear(bool); }; }
struct CompareByX { char x; }; struct CompareByY { char x; };
class KDCreatureBranch;
class CCArea { public:
 struct CreatureTreeEntry;
 char pad[0x584]; KDCreatureBranch* creatureTree;
 std::vector<KDCreatureNode*> treeLeavesByY,treeLeavesByX;
 char pad2[0x5e8-0x5a8]; unsigned unk5E8; char pad3[0x680-0x5ec]; ECBase::ECDynArray<unsigned> mobileObjectIds;
 void ResetCreatureTreePools(); IKDNode* AllocCreatureTreeNode(int);
 static KDCreatureBranch* BuildCreatureTreeNode(CCArea*,KDCreatureList*,KDCreatureList*,int);
 void RebuildCreatureTree();
};
namespace std {
 template<class T,class D,class P> void _Sort(T*,T*,D,P);
 template<class P> __forceinline void sortRange(KDCreatureNode** first,KDCreatureNode** last,P pred) { _Sort((CCArea::CreatureTreeEntry**)first,(CCArea::CreatureTreeEntry**)last,last-first,pred); }
 template<class P> __forceinline void sortNodes(vector<KDCreatureNode*>& v,P pred) { sortRange(v.begin(),v.finish(),pred); }
}
// FUNCTION: 0x00686C10
void CCArea::RebuildCreatureTree() {
 ResetCreatureTreePools(); creatureTree=0;
 unsigned count=mobileObjectIds.size(); unsigned* ids=mobileObjectIds.data();
 CClientExoApp* app=g_clientExoApp; CCParty* party=app->GetParty(); unk5E8=count;
 ((ECBase::ECDynArray<unsigned>*)&treeLeavesByY)->Clear(false); ((ECBase::ECDynArray<unsigned>*)&treeLeavesByX)->Clear(false);
 for(unsigned i=0;i<count;++i) { CCCreature* c=app->GetCreatureById(ids[i]); if(c && c->unk41C) { KDCreatureNode* n=(KDCreatureNode*)AllocCreatureTreeNode(0); n->SetCreature(c,(int)party); treeLeavesByY.append(n); treeLeavesByX.append(n); } }
 std::sortNodes(treeLeavesByX,CompareByX());
 std::sortNodes(treeLeavesByY,CompareByY());
 if(treeLeavesByY.size()) {
 KDCreatureNode** px=treeLeavesByX.data(); KDCreatureNode::LinkSorted(px,treeLeavesByX.size(),1); KDCreatureNode** py=treeLeavesByY.data(); KDCreatureNode::LinkSorted(py,treeLeavesByY.size(),0);
 KDCreatureList y; y.head=(KDCreatureNodeLayout*)treeLeavesByY[0]; y.node=(KDCreatureNodeLayout*)treeLeavesByY[treeLeavesByY.size()-1]; unsigned ny=treeLeavesByY.size(); y.count=ny;
 KDCreatureList x; x.head=(KDCreatureNodeLayout*)treeLeavesByX[0]; x.node=(KDCreatureNodeLayout*)treeLeavesByX[treeLeavesByX.size()-1]; unsigned nx=treeLeavesByX.size(); x.count=nx;
 creatureTree=BuildCreatureTreeNode(this,&y,&x,0);
 }
}
