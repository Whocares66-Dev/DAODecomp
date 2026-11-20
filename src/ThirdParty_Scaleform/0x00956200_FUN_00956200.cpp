class GRenderer { public: class Cxform { public: int data[8]; Cxform(); }; };
class GMatrix2D { public: int data[6]; void SetIdentity(); };
class GFxPlaceObject2 {
public:
 virtual void vfunction0();
 GFxPlaceObject2();
 int unk4, unk8;
 GRenderer::Cxform colorTransform;
 GMatrix2D matrix;
 int unk44;
 float unk48;
 int unk4C, unk50;
 unsigned short unk54;
 unsigned char unk56, unk57;
 int unk58, unk5C, unk60, unk64, unk68;
};
__forceinline void InitializePlacement(GRenderer::Cxform* p) {
 GMatrix2D* m = (GMatrix2D*)(p + 1);
 m->SetIdentity();
 *(volatile int*)((char*)p + 0x44) = 0x40000;
 *(volatile int*)((char*)p + 0x4c) = 0;
 *(volatile float*)((char*)p + 0x3c) = 0.0f;
 *((volatile char*)p + 0x4a) = 0;
 *((volatile char*)p + 0x4b) = 0;
 *(volatile int*)((char*)p + 0x40) = 0;
 *(volatile short*)((char*)p + 0x48) = 0;
 *(volatile int*)((char*)p + 0x38) = 0;
}
// Initializes the placement object's transform and fields.
// FUNCTION: 0x00956200
GFxPlaceObject2::GFxPlaceObject2() {
 InitializePlacement(&colorTransform);
 unk60 = 0; unk64 = 0; unk68 = 0; unk4 = 0; unk8 = 0; unk5C = 0;
}

