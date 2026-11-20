class GRefCountBaseImpl {
public:
 GRefCountBaseImpl();
 virtual ~GRefCountBaseImpl() throw();
 int unk4, unk8, unkC;
};
struct GFxConstShapeNoStyles;
struct GFxSwfPathData;
struct ScaleformObject {
 int unk0, unk4;
 ScaleformObject* FUN_00946A50(ScaleformObject*);
};
struct FUN_00945810_Object {
 int unk0, unk4;
 FUN_00945810_Object() : unk0(0), unk4(0) {}
 void GetSize(float*,float*);
};
struct PathData {
 PathData(int) throw();
 char pad0[0x14];
 int unk14, unk18, unk1C;
 unsigned char unk20;
 char pad21[0x74-0x21];
};
template<class S, class D> class GFxVirtualPathIterator : public GRefCountBaseImpl {
public:
 PathData data;
 FUN_00945810_Object bounds;
 int unk8C;
 float unk90, unk94;
 int unk98, unk9C, unkA0;
 GFxVirtualPathIterator(int) throw();
};
// Initializes an iterator and its path bounds.
// FUNCTION: 0x00948D40
template<> GFxVirtualPathIterator<GFxConstShapeNoStyles,GFxSwfPathData>::GFxVirtualPathIterator(int arg) throw() : data(arg) {


 if (data.unk20 == 1) { unk8C = 4; return; }
 unk8C = 0;
 PathData* p = &data;
 unk98 = p->unk14;
 unk9C = p->unk18;
 unkA0 = p->unk1C;
 ScaleformObject temp;
 temp.FUN_00946A50((ScaleformObject*)p);
 FUN_00945810_Object* b = &bounds;
 b->unk0 = temp.unk0;
 b->unk4 = temp.unk4;
 b->GetSize(&unk90, &unk94);
}





