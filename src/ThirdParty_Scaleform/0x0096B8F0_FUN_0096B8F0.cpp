template<class T> struct GPoint { T x,y; };
struct GMatrix2D { float m[6]; void SetIdentity(); void SetInverse(const GMatrix2D&); GMatrix2D& Prepend(const GMatrix2D&); void Transform(GPoint<float>*, const GPoint<float>&) const; void TransformByInverse(GPoint<float>*, const GPoint<float>&) const; GMatrix2D* FUN_0092AB10(GMatrix2D*); };
template<class T> struct GArrayDataBase { T* data; unsigned size; unsigned capacity; void Clear(); };
struct GFxSprite;
struct Obj { bool FUN_009DBE40(GPoint<float>*, bool, GFxSprite*); };
struct Context { int FUN_00965460(); };
struct GFxSprite {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual bool f0c();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24();
 virtual float* f28(float*, GMatrix2D*); virtual void f2c(); virtual bool f30(GPoint<float>*, unsigned);
 virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6c(); virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7c(); virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8c(); virtual void f90(); virtual void f94(); virtual bool f98();
 char pad04[0x44]; GMatrix2D matrix; unsigned short unk60; char pad62[6]; unsigned short unk68; unsigned char unk6A; char pad6B[0x21]; unsigned short unk8C : 11; unsigned short unk8CFlag : 1; unsigned short unk8CRest : 4; char pad8E[0x16];
 struct Entry { int unk0; GFxSprite* sprite; } *unkA4; int unkA8; char padAC[0x108]; Obj* unk1B4; char pad1B8[0x10]; unsigned char unk1C8;
 void FUN_0096B020(void**, const GPoint<float>*, bool);
 bool FUN_0096B8F0(GPoint<float>*, unsigned);
};
void __fastcall FUN_0096B020(char*, void*, void**, const GPoint<float>*, int);
// Tests a point against a sprite's mask, children, and attached object.
// FUNCTION: 0x0096B8F0
bool GFxSprite::FUN_0096B8F0(GPoint<float>* point, unsigned flags) {
 if ((unsigned char)(unk8CFlag)) return false;
 union { float rect[4]; GMatrix2D matrix; GArrayDataBase<char> results; } work;
 GMatrix2D tmp;
 __declspec(align(8)) struct { union { int count; GPoint<float> inverse; }; union { GPoint<float> mask; bool test; }; GPoint<float> p; } temp;
 if (!(unk6A & 1)) {
  tmp.SetIdentity(); float* r = f28(work.rect, &tmp);
  if (!(point->x <= r[2] && point->x >= r[0] && point->y <= r[3] && point->y >= r[1])) return false;
 }
 unsigned char visible = flags & 2;
 if (visible && !f0c()) return false;
 temp.count = unkA8;
 GFxSprite* mask = (GFxSprite*)((Context*)this)->FUN_00965460();
 if (mask && mask->f98() && !(mask->unk1C8 & 4)) {
  GMatrix2D& transform = work.matrix; transform.SetIdentity();
  transform.SetInverse(*((GMatrix2D*)mask)->FUN_0092AB10(&tmp));
  transform.Prepend(*((GMatrix2D*)this)->FUN_0092AB10(&tmp));
  transform.Transform(&temp.mask,*point);
  if (!mask->f30(&temp.mask,flags)) return false;
 }
 GArrayDataBase<char>& results = work.results; results.data=0; results.size=0; results.capacity=0;
 temp.test = (flags & 1) != 0;
 FUN_0096B020((void**)&results, point, (flags & 1) != 0);
 GMatrix2D transform; transform.SetIdentity();
 temp.p.x=point->x; temp.p.y=point->y;
 for (int i = temp.count - 1; i >= 0; --i) {
  GFxSprite* child = unkA4[i].sprite;
  if (visible && !child->f0c()) continue;
  if (results.size && (!results.data[i] || child->unk68 > 0)) continue;
  for (int j=0;j<6;++j) transform.m[j] = child->matrix.m[j];
  transform.TransformByInverse(&temp.inverse,*point); temp.p.x=temp.inverse.x; temp.p.y=temp.inverse.y;
  if (child->f30(&temp.p,flags)) { results.Clear(); return true; }
 }
 if (unk1B4 && unk1B4->FUN_009DBE40(point,temp.test,this)) { results.Clear(); return true; }
 results.Clear(); return false;
}

