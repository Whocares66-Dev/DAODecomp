void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector { public:
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
 class const_iterator { public:
 const vector* _Mycont; T* _Myptr;
 __forceinline const_iterator(T* p,const vector* v):_Mycont(v),_Myptr(p) {
 if(!(v->_Myfirst<=p && p<=v->_Mylast)) _invalid_parameter_noinfo();
 }
 __forceinline const T& operator*() const {
 if(!(_Myptr<_Mycont->_Mylast)) _invalid_parameter_noinfo();
 return *_Myptr;
 }
 __forceinline const_iterator& operator+=(int n) {
 if(!(_Myptr+n<=_Mycont->_Mylast && _Myptr+n>=_Mycont->_Myfirst)) _invalid_parameter_noinfo();
 _Myptr+=n; return *this;
 }
 __forceinline const_iterator operator-(int n) const { const_iterator t=*this; return t+=-n; }
 };
 __forceinline unsigned size() const {return _Myfirst==0?0:unsigned(_Mylast-_Myfirst);}
 __forceinline const_iterator begin() const {return const_iterator(_Myfirst,this);}
 __forceinline const_iterator end() const {return const_iterator(_Mylast,this);}
 __forceinline const T* first() const { if(size()) return &*begin(); return 0; }
 __forceinline const T* last() const {return size()? &*(end()-1)+1:0;}
};
}
class CRoom { public: int pad0[5]; int roomId; };
namespace GraphicsStructures {
class ObjectNode {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
 virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
 virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
 virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void SetRoom(CRoom*);
};
class ObjectNodeLight {
public:
 int pad0[4]; std::vector<ObjectNode*> children;
 int pad1[(0x168-0x20)/4]; int roomIdMember;
 int pad2[(0x188-0x16c)/4]; CRoom* room;
 void SetRoom(CRoom* r);
};
}
// FUNCTION: 0x0053D150
void GraphicsStructures::ObjectNodeLight::SetRoom(CRoom* r) {
 int id = -1;
 if(r) id=r->roomId;
 roomIdMember=id; room=r;
 const std::vector<ObjectNode*>& nodes=children;
 for(ObjectNode* const* it=nodes.first(); it!=nodes.last(); ++it)
  (*it)->SetRoom(r);
}


