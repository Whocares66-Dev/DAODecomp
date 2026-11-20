struct Node { Node* next; };
struct State { char pad[0x30]; Node* unk30; Node* unk34; int unk38; Node* unk3C; int unk40; Node* unk44; Node* unk48; int unk4C; Node* unk50; };
// Splices two pending lists into the main list.
// FUNCTION: 0x0094D540
void __fastcall FUN_0094D540(State* s) {
 if (s->unk3C || s->unk48) {
  if (s->unk3C) {
   if (!s->unk34) { s->unk44->next = s->unk30; s->unk30 = s->unk3C; }
   else { s->unk44->next = s->unk34->next; s->unk34->next = s->unk3C; }
   s->unk34 = s->unk44; s->unk40 = 0; s->unk44 = 0; s->unk3C = 0;
  }
  if (s->unk48) {
   if (!s->unk34) { s->unk50->next = s->unk30; s->unk30 = s->unk48; }
   else { s->unk50->next = s->unk34->next; s->unk34->next = s->unk48; }
   s->unk34 = s->unk50; s->unk4C = 0; s->unk50 = 0; s->unk48 = 0;
  }
 }
}
