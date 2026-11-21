struct Item { unsigned a,b,c; char pad[20]; unsigned short x,y; };
struct GFx_PagedPairArray {
 void* FUN_009E0160(unsigned*);
 void FUN_009E0210(unsigned*, Item**);
};
struct Owner {
 unsigned min; char pad[16]; unsigned max; char pad2[100]; GFx_PagedPairArray array;
 Item* FUN_009DF5D0(unsigned,unsigned);
 Item* FUN_009DF610(unsigned,unsigned);
 Item* FUN_009DFAC0(unsigned,unsigned);
 void FUN_00972E00(Item*);
 Item* FUN_009E0270(unsigned*,unsigned,unsigned);
};
// Allocates an item, copies its key, and adds it to the lookup array.
// FUNCTION: 0x009E0270
Item* Owner::FUN_009E0270(unsigned* key, unsigned width, unsigned height) {
 if (height <= max && width && height) {
  if (height < min) min = height;
  if (width < min) min = width;
  Item* item = FUN_009DF5D0(width,height);
  if (item || (item = FUN_009DF610(width,height)) || (item = FUN_009DFAC0(width,height))) {
   item->a=key[0]; item->b=key[1]; item->c=key[2]; item->x=0; item->y=0;
   FUN_00972E00(item);
   if (!array.FUN_009E0160(key)) array.FUN_009E0210(key,&item);
  }
  return item;
 }
 return 0;
}


