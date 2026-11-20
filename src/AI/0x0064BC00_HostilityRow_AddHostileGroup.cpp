void __cdecl _invalid_parameter_noinfo();
extern unsigned int DAT_00c348b4;
namespace ECBase {
template<class T> class ECDynArray {
public:
 ECDynArray(unsigned int count);
 void InsertAt(const T* value, unsigned int index);
 void push_back(const T* value);
 int unk0; T* first; T* last; int unkC;
 int Size() const { return first == 0 ? 0 : (int)(last-first); }
 T& operator[](unsigned int i) { if (i < (unsigned int)Size()) { if (!(i < (unsigned int)Size())) _invalid_parameter_noinfo(); return first[i]; } return DAT_00c348b4; }
};
}
class HostilityRow {
public:
 int AddHostileGroup(unsigned int group);
 int unk0; ECBase::ECDynArray<unsigned int>* groups;
};
// FUNCTION: 0x0064BC00
int HostilityRow::AddHostileGroup(unsigned int group) {
 unsigned int index = 0;
 if (!groups) groups = new ECBase::ECDynArray<unsigned int>(0);
 if (!groups->Size()) { groups->push_back(&group); return 1; }
 {
  unsigned int value = group;
  while (index < (unsigned int)groups->Size()) {
   if (value == (*groups)[index]) return 0;
   if (value < (*groups)[index]) {
    groups->InsertAt(&group,index); return 1;
   }
   ++index;
  }
 }
 groups->push_back(&group); return 1;
}



