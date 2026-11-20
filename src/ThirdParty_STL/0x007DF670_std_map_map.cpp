namespace CutscenePlayer { struct ActorDependencyList { int pad[4]; }; }
struct Map;
struct TreeIter { void* tree; void* node; TreeIter(void* t, void* n) : tree(t), node(n) {} };
namespace std { template<class K, class V> struct map { int unk0; void* head; int size; TreeIter erase(TreeIter first, TreeIter last); }; template<class T> struct list { void _Tidy() throw(); }; }
struct Map : std::map<unsigned int, CutscenePlayer::ActorDependencyList> { int pad0; std::list<int> defaultValue; ~Map(); };
void __cdecl operator_delete(void* p);
// FUNCTION: 0x007DF670
Map::~Map() { defaultValue._Tidy(); erase(TreeIter(this, *(void**)head), TreeIter(this, head)); operator_delete(head); head = 0; size = 0; }
