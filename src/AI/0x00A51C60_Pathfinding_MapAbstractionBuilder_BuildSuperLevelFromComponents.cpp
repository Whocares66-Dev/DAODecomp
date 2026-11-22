void __cdecl _invalid_parameter_noinfo();
namespace ECMemory { void __cdecl operator_delete(void*) throw(); }
namespace std {
template<class T> class vector {
public:
 int allocator; T* first; T* last; T* endptr;
 vector() : first(0), last(0), endptr(0) {}
 vector(unsigned n, const T& value);
 vector(unsigned n, const T& value, int) { this->vector::vector(n,value); }
 ~vector() { if(first) ECMemory::operator_delete(first); first=0; last=0; endptr=0; }
 unsigned size() const { return first == 0 ? 0 : last-first; }
 T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 void push_back(const T*);
 struct iterator {
  const void* container; T* ptr;
  iterator(vector* v,T* p) : container(v),ptr(p) {}
  iterator& operator+=(int off) {
   const vector* v = (const vector*)container;
   if (ptr+off > v->last || ptr+off < v->first) _invalid_parameter_noinfo();
   ptr += off; return *this;
  }
  iterator operator-(int off) const { iterator tmp=*this; tmp+=-off; return tmp; }
  T& operator*() const {
   if (ptr >= ((const vector*)container)->last) _invalid_parameter_noinfo();
   return *ptr;
  }
 };
 iterator end() { T* p=last; if (!(first <= p && p <= last)) _invalid_parameter_noinfo(); return iterator(this,p); }
 T& back() { return *(end()-1); }
 iterator insert(iterator where,const T& value);
 unsigned capacity() const { return first ? endptr-first : 0; }
 void append(const T& v) {
   if (size() < capacity()) { T* p=last; *p = v; last=p+1; }
   else insert(end(),v);
 }
};
}
namespace Pathfinding {
class Grid;
class MapAbstraction {
public:
 int blockSize, blockColumns, blockRows; int pad[23];
 MapAbstraction(Grid*,int,const std::vector<void*>&,const std::vector<unsigned char>&);
 ~MapAbstraction() { Free(); }
 void Free() throw(); int EntranceCount(int);
};
class VisitedSet;
class MapAbstractionBuilder {
public:
 int pad[14]; int blockSide; int pad3[2]; Grid* gridPtr;
 int CountConnectedEntrances(MapAbstraction*,unsigned,unsigned,VisitedSet* volatile);
 void BuildSuperLevel(MapAbstraction*,void*,void*,std::vector<unsigned>*);
 void BuildSuperLevelFromComponents(void*,void*);
};
}
using namespace Pathfinding;
// FUNCTION: 0x00A51C60
void MapAbstractionBuilder::BuildSuperLevelFromComponents(void* a, void* b)
{
 std::vector<unsigned> entrances;
 std::vector<unsigned> counts;
 unsigned maxIndex = 0;
 MapAbstraction abstraction(gridPtr,blockSide,*(std::vector<void*>*)a,*(std::vector<unsigned char>*)b);
 union { unsigned packed; struct { unsigned short block, entrance; } parts; } entry;
 entry.packed = 0;
 std::vector<unsigned> visited(abstraction.blockColumns * abstraction.blockRows,entry.packed,0);
 for (int block=0; block<abstraction.blockColumns*abstraction.blockRows; ++block) {
  for (int entrance=0; entrance<abstraction.EntranceCount(block); ++entrance) {
   if (!((visited[block] >> entrance) & 1)) {
    entry.parts.block = (unsigned short)block; entry.parts.entrance = (unsigned short)entrance;
    entrances.push_back(&entry.packed);
    int count = CountConnectedEntrances(&abstraction,block,entrance,(VisitedSet*)&visited);
    counts.append(count);
    if ((int)counts.back() > (int)counts[maxIndex]) maxIndex=counts.size()-1;
   }
  }
 }
 BuildSuperLevel(&abstraction,a,b,&entrances);
}
