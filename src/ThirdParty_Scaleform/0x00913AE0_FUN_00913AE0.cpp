namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GImageBase { void FUN_00419270(int,int,unsigned); };
struct GImage {
 int unk0, unk4; struct VTable { void* addref; void (__fastcall *release)(GImage*, int); } *unk8; int unkC; GImageBase base; char pad[0x24];
 GImage(int,unsigned,unsigned) throw();
 void* operator new(unsigned n) throw() { int* p=(int*)GMemory::Alloc(n); if(p) { p[1]=0x56471e89; p[2]=0x9fe1234a; } return p; }
};
struct GImageInfo {
 int pad[10]; GImageInfo(GImage*, bool) throw();
 void* operator new(unsigned n) throw() { int* p=(int*)GMemory::Alloc(n); if(p) { p[1]=0x56471e89; p[2]=0x9fe1234a; } return p; }
};
// Creates a colored image from a character pattern and wraps it in image info.
// FUNCTION: 0x00913AE0
GImageInfo* FUN_00913AE0() {
 GImage* image = new GImage(1,0x39,0x24);
 if (image) {
  int y=0;
  const char* pattern = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaarr#rrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr##rg##gg##g#ggg###g##ggg#gg#g#g#g#gg#ggggbb#bb#b#b#b#bb#b##bbb#bb#b#b#bb###b##by###y#y#y#yyyy#yyyyyyyyyyyyyyy###yyyyycccccccccccccccccccccccccccccccccccccc";
  for (; y<12; ++y) {
   int x=0;
   do {
    unsigned color=0;
    switch (pattern[y*19+x]) { default: break; case '#': color=0xff000000; break; case 'r': color=0x80ff2020; break; case 'g': color=0x8020ff20; break; case 'b': color=0x802020ff; break; case 'y': color=0x80ffff00; break; case 'a': color=0x80ff00ff; break; case 'c': color=0x8000ffff; break; }
    for(int j=0;j<3;j++) for(int i=0;i<3;i++) image->base.FUN_00419270(3*x+i,3*y+j,color);
    ++x;
   } while(x<19);
  }
 }
 GImageInfo* info=new GImageInfo(image,false);
 if(image) image->unk8->release(image,0);
 return info;
}

