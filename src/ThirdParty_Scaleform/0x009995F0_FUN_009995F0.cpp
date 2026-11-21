struct ObjectView {
 char pad0[0x40]; unsigned count; float left, top, right, bottom; unsigned position; char pad58[0x14c-0x58]; unsigned char flags; unsigned char flags2;
 bool FUN_00991C00(unsigned); bool FUN_00991C50(unsigned); bool FUN_00991CA0(unsigned);
};
struct ScaleformObject { unsigned FUN_009975E0(); };
int FUN_00990C10(int);
struct FUN_009992E0_owner {
 char pad[0x10]; ObjectView* obj;
 char FUN_009992E0(unsigned, float*, int*, int*, char);
 bool FUN_009995F0(unsigned, unsigned, char);
};
// Adjusts the view position and selected index to bring a rectangle into view.
// FUNCTION: 0x009995F0
bool FUN_009992E0_owner::FUN_009995F0(volatile unsigned index, unsigned arg, char flag) {
 float rect[4]; bool changed = false;
 if (!FUN_009992E0(index, rect, (int*)&index, 0, (char)arg)) goto done;
 {
  ObjectView* view = obj;
  if (!flag) rect[2] = rect[0] + 20.0;
  if (!(view->right >= rect[2]) || !(view->bottom >= rect[3]) || !(rect[0] >= view->left) || !(view->top <= rect[1])) {
  if (!(view->flags & 0x30)) {
   int old = view->position;
   int pos = view->position;
   if (rect[2] > view->right) pos += (int)((float)FUN_00990C10(60) + (rect[2] - view->right) - 20.0);
   else if (rect[0] < view->left) { pos -= FUN_00990C10(60) + (int)(view->left - rect[0]); if (pos < 0) pos = 0; }
   if (!(view->flags2 & 8) || pos < old) changed = view->FUN_00991C00(pos);
   ObjectView* target = obj;
   unsigned selected = index;
   if (selected < target->count) changed |= target->FUN_00991C50(selected);
   else if (selected > ((ScaleformObject*)target)->FUN_009975E0()) changed |= obj->FUN_00991CA0(selected);
  }
 }
 }
 done:
 return changed;
}









