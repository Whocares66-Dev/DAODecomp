#include <stddef.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
void __cdecl operator delete(void*) throw();
namespace std {
struct _Container_base {};
struct _Iterator_base { const _Container_base* _Mycont; };
template<class T,class D,class P,class R> struct _Ranit : _Iterator_base {};
template<class T> class allocator {
public:
 typedef int difference_type;
 typedef T* pointer; typedef const T* const_pointer;
 typedef T& reference; typedef const T& const_reference;
 template<class U> struct rebind { typedef allocator<U> other; };
 unsigned max_size() const { return (unsigned)-1/sizeof(T); }
 T* allocate(unsigned);
 void deallocate(T* p,unsigned) { ::operator delete(p); }
};
template<class T,class A> __forceinline void _Destroy_range(T* first,T* last,A&) { for(;first!=last;++first) first->~T(); }

template<class _Ty,
	class _Ax>
	class vector;

		// The VC8 checked iterators retain their container for bounds validation.
template<class T,class A>
class _Vector_const_iterator : public _Ranit<T,typename A::difference_type,typename A::const_pointer,typename A::const_reference> {
public:
 typedef vector<T,A> Vec;
 typedef _Vector_const_iterator<T,A> Self;
 typename A::pointer _Myptr;
 _Vector_const_iterator(typename A::pointer p,const _Container_base* v) {
  if(!(v!=0 && ((Vec*)v)->_Myfirst<=p && p<=((Vec*)v)->_Mylast)) _invalid_parameter_noinfo();
  this->_Mycont=v; _Myptr=p;
 }
 typename A::const_reference operator*() const {
  if(!(this->_Mycont!=0)) _invalid_parameter_noinfo();
  if(!(_Myptr<((Vec*)this->_Mycont)->_Mylast)) _invalid_parameter_noinfo();
  return *_Myptr;
 }
 Self& operator+=(typename A::difference_type n) {
  if(!(this->_Mycont!=0)) _invalid_parameter_noinfo();
  if(!(_Myptr+n<=((Vec*)this->_Mycont)->_Mylast && _Myptr+n>=((Vec*)this->_Mycont)->_Myfirst)) _invalid_parameter_noinfo();
  _Myptr+=n; return *this;
 }
};
template<class T,class A> class _Vector_iterator : public _Vector_const_iterator<T,A> {
public:
 typedef _Vector_iterator<T,A> Self;
 typedef _Vector_const_iterator<T,A> Base;
 _Vector_iterator(typename A::pointer p,const _Container_base* v):Base(p,v) {}
 typename A::reference operator*() const { return (typename A::reference)**(Base*)this; }
 Self& operator+=(typename A::difference_type n) { (*(Base*)this)+=n; return *this; }
 Self& operator-=(typename A::difference_type n) { return *this+=-n; }
 Self operator-(typename A::difference_type n) const { Self t=*this; return t-=n; }
};

// TEMPLATE CLASS _Vector_val
template<class _Ty,
	class _Alloc>
	class _Vector_val
		: public _Container_base
	{	// base class for vector to hold allocator _Alval
protected:
	_Vector_val(_Alloc _Al = _Alloc())
		: _Alval(_Al)
		{	// construct allocator from _Al
		}

	typedef typename _Alloc::template
		rebind<_Ty>::other _Alty;

	_Alty _Alval;	// allocator object for values
	};

		
template<class T, class A> class vector : public _Vector_val<T,A> {
public:
 typedef _Vector_val<T,A> Base;
 typedef typename Base::_Alty Alloc;
 typedef _Vector_iterator<T,Alloc> iterator;
 typedef _Vector_const_iterator<T,Alloc> const_iterator;
 T* _Myfirst; T* _Mylast; T* _Myend;
 vector() : Base() { _Buy(0); }
 ~vector() { _Tidy(); }
 bool _Buy(unsigned n) {
  _Myfirst=0; _Mylast=0; _Myend=0;
  if(n==0) return false;
  else if(this->_Alval.max_size()<n) _Xlen();
  else { _Myfirst=this->_Alval.allocate(n); _Mylast=_Myfirst; _Myend=_Myfirst+n; }
  return true;
 }
 void _Xlen() const;
 void _Destroy(T* a,T* b) { _Destroy_range(a,b,this->_Alval); }
 void _Tidy() throw() { if(_Myfirst) { _Destroy(_Myfirst,_Mylast); this->_Alval.deallocate(_Myfirst,_Myend-_Myfirst); } _Myfirst=0; _Mylast=0; _Myend=0; }
 unsigned size() const { return _Myfirst==0 ? 0 : _Mylast-_Myfirst; }
 bool empty() const { return size()==0; }
 T& operator[](unsigned i) { if(!(i<size())) _invalid_parameter_noinfo(); return *(_Myfirst+i); }
 iterator end() { return iterator(_Mylast,this); }
 T& back() { return *(end()-1); }
 void pop_back() { if(!empty()) { _Destroy(_Mylast-1,_Mylast); --_Mylast; } }
 void push_back(const T&);
};
}
namespace EC { class ITimer; }
namespace Pathfinding {
class MapAbstraction { public: int BlockOfCell(int,int); int RegionOfCell(int,int); int ParentBlock(int); int ParentEntrance(int,int); void OverrideEntrancePlace(int,int,int,int); void RestoreEntrancePlaces(); };
class Grid { public: char pad[0x54]; MapAbstraction* abstraction; int ColumnOfPoint(float*); int RowOfPoint(float*); };
struct AreaGridEntry { Grid* grid; };
class SearchEnvironment {
public:
 virtual ~SearchEnvironment() {}
 virtual void GetSuccessors()=0;
 virtual void Cost()=0;
 virtual bool IsDoorCell(unsigned)=0;
 bool wide;
};
class __declspec(novtable) MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
 virtual ~MapAbstractionSearchEnvironment() throw() {}
 virtual void GetSuccessors();
 virtual void Cost();
 virtual bool IsDoorCell(unsigned);
 MapAbstraction* abstraction; Grid* grid; std::vector<unsigned, std::allocator<unsigned> > routeMask;
 MapAbstractionSearchEnvironment(MapAbstraction*,Grid*);
 void SetRouteMask(std::vector<unsigned, std::allocator<unsigned> >*);
};
class AbstractSearch { public: char pad[0x64]; int Search(SearchEnvironment*,unsigned,unsigned,std::vector<unsigned, std::allocator<unsigned> >*,EC::ITimer*,float); };
struct PathSearch { int unk0; std::vector<unsigned, std::allocator<unsigned> > route; std::vector<unsigned, std::allocator<unsigned> > mask; };
class Pathfinder { public: AbstractSearch abstractSearch; char pad[0x68]; EC::ITimer* timer; float timeLimit; int unkD4; AreaGridEntry* areaGrid; int ReplanLongRoute(float*,PathSearch*); };
}
// FUNCTION: 0x00A4DDA0
int Pathfinding::Pathfinder::ReplanLongRoute(float* goalPoint, PathSearch* pathSearch)
{
    Grid* grid;
    MapAbstraction* abstraction;
    if (areaGrid && (grid = areaGrid->grid) && (abstraction = grid->abstraction)) {
        MapAbstractionSearchEnvironment env(abstraction, grid);
        int col = grid->ColumnOfPoint(goalPoint);
        int row = grid->RowOfPoint(goalPoint);
        int block = abstraction->BlockOfCell(col, row);
        unsigned region = abstraction->RegionOfCell(col, row);
        if (region == (unsigned)-1)
            return 8;

        std::vector<unsigned, std::allocator<unsigned> >& route = pathSearch->route;
        route.pop_back();
        route.pop_back();
        std::vector<unsigned, std::allocator<unsigned> > mask;
        int parent = abstraction->ParentBlock(route.back() >> 16);
        int entrance = abstraction->ParentEntrance(route.back() >> 16, route.back() & 0xffff);
        for (unsigned i = 0; i < pathSearch->mask.size(); ++i) {
            mask.push_back(pathSearch->mask[i]);
            if (pathSearch->mask[i] == ((parent << 16) | (entrance & 0xffff)))
                break;
        }
        env.SetRouteMask(&mask);

        if (block != -1) {
            if (true) {
            std::vector<unsigned, std::allocator<unsigned> > result;
            abstraction->OverrideEntrancePlace(block, region, col, row);
            abstractSearch.Search(&env, route.back(), (block << 16) | region,
                                  &result, timer, timeLimit);
            abstraction->RestoreEntrancePlaces();
            while (!result.empty()) {
                if (result.back() != route.back())
                    route.push_back(result.back());
                result.pop_back();
            }
              return 4;
            }
        }
    }
    return 5;
}


