struct Data {
 char pad0[0x20]; unsigned char type; char pad21[0xb];
 int x,y; char pad34[0x20]; int dx2,dy2,dx1,dy1,dx,dy; float scale; unsigned char flags;
 void FUN_00944C90();
};
struct Result { float x1,y1,x2,y2; bool flag; };
struct Reader { Data* data; int count; void FUN_00945840(Result*, bool); };
// Reads a line or curve segment and advances the stream.
// FUNCTION: 0x00945840
void Reader::FUN_00945840(Result* out, bool midpoint) {
 switch(data->type) {
 case 0x85:
  out->x1 = (float)(data->dx1 + data->x);
  out->y1 = (float)(data->dy1 + data->y);
  data->x += data->dx1 + data->dx2;
  data->y += data->dy1 + data->dy2;
  out->x2 = (float)data->x;
  out->y2 = (float)data->y;
  if (data->flags & 0x80) {
   out->x1 = data->scale * out->x1; out->y1 = data->scale * out->y1;
   out->x2 = data->scale * out->x2; out->y2 = data->scale * out->y2;
  }
  out->flag = true;
  ++count; data->FUN_00944C90(); return;
 case 0x84:
  out->x2 = (float)(data->dx + data->x);
  out->y2 = (float)(data->dy + data->y);
  if (midpoint) {
   out->x1 = (float)(data->x + data->dx * 0.5);
   out->y1 = (float)(data->dy * 0.5 + data->y);
   if (data->flags & 0x80) {
    out->x1 = data->scale * out->x1; out->y1 = data->scale * out->y1;
    out->x2 = data->scale * out->x2; out->y2 = data->scale * out->y2;
   }
   out->flag = true;
  } else {
   if (data->flags & 0x80) { out->x2 = data->scale * out->x2; out->y2 = data->scale * out->y2; }
   out->flag = false;
  }
  data->x += data->dx; data->y += data->dy;
 }
 ++count; data->FUN_00944C90();
}
