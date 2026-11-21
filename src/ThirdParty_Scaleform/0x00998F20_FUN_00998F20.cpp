struct Triple { int a,b,c; };
struct Color { unsigned char r,g,b,a; Color(unsigned char red,unsigned char green,unsigned char blue,unsigned char alpha) { b=blue; r=red; a=alpha; g=green; } };
struct Entry {
 Triple value; unsigned char type;
 Entry() : type(0) {}
 Entry(unsigned char t) : type(t) {}
 Entry& operator=(const Entry& e) { for (int i=2; i>=0; --i) ((int*)&value)[2-i]=((const int*)&e.value)[2-i]; type=e.type; return *this; }
};
struct Data { Entry entries[5]; unsigned char flags;
 __forceinline void Set(int index, const Entry& e) { flags |= 1<<index; entries[index]=e; }
};
// Initializes five tagged default values and marks them present.
// FUNCTION: 0x00998F20
Data FUN_00998F20() {
 Data result;
 result.flags=0;
 result.Set(0,Entry(3));
 result.Set(1,Entry(2));
 result.Set(2,Entry(1));
 { Entry e(0x18); e.value.a=0xff000000; e.value.b=-1; result.Set(3,e); }
 { Entry e(0x21); Color c(0,255,0,0); e.value.c=*(int*)&c; result.Set(4,e); }
 return result;
}




