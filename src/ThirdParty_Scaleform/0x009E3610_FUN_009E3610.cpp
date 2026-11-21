// best attempt, score 20 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00C3FC34, 0x00C3FC38, 0x00C3FC3C, 0x00C3FC40, 0x00C3FC44 empty library names cannot be declared truthfully: these are compiler-generated function-local static objects; all bytes match and checker rejects their generated names. Explicit case 0 fixed switch and static guard instruction selection.
class GFxVertexInterface { public: virtual ~GFxVertexInterface(); };
class GFxVertexInterface_XY16i { public: virtual ~GFxVertexInterface_XY16i(); };
class GFxVertexInterface_XY32f { public: virtual ~GFxVertexInterface_XY32f(); };
class GFxVertexInterface_XY16iC32 { public: virtual ~GFxVertexInterface_XY16iC32(); };
class GFxVertexInterface_XY16iCF32 { public: virtual ~GFxVertexInterface_XY16iCF32(); };
extern int DAT_00c1b97c, DAT_00c1b988, DAT_00c1b994, DAT_00c1b9a0, DAT_00c1b9ac;
// Initializes vertex interfaces and selects a vertex descriptor.
// FUNCTION: 0x009E3610
void* __stdcall FUN_009E3610(unsigned type) {
 static GFxVertexInterface a;
 static GFxVertexInterface_XY16i b;
 static GFxVertexInterface_XY32f c;
 static GFxVertexInterface_XY16iC32 d;
 static GFxVertexInterface_XY16iCF32 e;
 switch(type) {
 case 0: return &DAT_00c1b97c;
 case 1: return &DAT_00c1b988;
 case 2: return &DAT_00c1b994;
 case 3: return &DAT_00c1b9a0;
 case 4: return &DAT_00c1b9ac;
 default: return &DAT_00c1b97c;
 }
}

