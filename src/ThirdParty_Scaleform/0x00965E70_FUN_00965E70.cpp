struct Outer;
struct ScaleformObject { int GetValue(); };
struct Item;
struct List { Item** items; unsigned count; };
struct Item {
 virtual void vf00(); virtual void vf04(); virtual void Apply(Outer*, int); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual char Check();
 void FUN_00917F50(Outer*, void*, char);
};
struct Collection {
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual char GetList(List*, unsigned);
 char pad04[0x18]; ScaleformObject* object;
};
struct Link { char pad[0x10]; Collection* collection; };
struct Arg { char pad[0x1c]; Link* link; };
struct Outer { void FUN_00965E70(Arg*); };
void __fastcall FUN_00964E90(Outer*);
// Iterates the collection and applies each item to the receiver.
// FUNCTION: 0x00965E70
void Outer::FUN_00965E70(Arg* arg) {
 Collection* collection = arg->link->collection;
 unsigned i = 0;
 unsigned count = collection->object->GetValue();
 for (; i < count; ++i) {
  List list = {0, 0};
  if (collection->GetList(&list, i)) {
   for (unsigned j = 0; j < list.count; ++j) {
    Item* item = list.items[j];
    if (item->Check()) item->FUN_00917F50(this, arg, 1);
    else item->Apply(this, 0);
   }
  }
 }
 FUN_00964E90(this);
}

