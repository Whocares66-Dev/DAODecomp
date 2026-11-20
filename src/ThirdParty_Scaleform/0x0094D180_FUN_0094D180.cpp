namespace GMemory { void __stdcall Free(void*); }
struct Data { char pad[0x28]; };
void __fastcall FUN_009CEB60(Data*);
void __cdecl FUN_0094D0E0(void*);
class GFxShapeBase { public: virtual ~GFxShapeBase() throw(); char pad[0x30]; };
class Line { public: virtual ~Line(); char pad[0x14]; };
class GFxConstShapeWithStyles : public GFxShapeBase { public:
 int unk34; Data* fills; Line* lines; unsigned fillCount; unsigned lineCount;
 virtual ~GFxConstShapeWithStyles() throw();
};
// Destroys the shape's fill and line styles and releases their arrays.
// FUNCTION: 0x0094D180
GFxConstShapeWithStyles::~GFxConstShapeWithStyles() throw() {
 FUN_0094D0E0(&unk34);
 for(unsigned i=0;i<fillCount;++i) FUN_009CEB60(&fills[i]);
 GMemory::Free(fills);
 for(unsigned j=0;j<lineCount;++j) lines[j].~Line();
 GMemory::Free(lines);
}
