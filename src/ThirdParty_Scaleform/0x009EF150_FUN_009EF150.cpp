struct VertexPair { unsigned c,d; };
struct SegmentTemps { float t,u,y,x,iy,ix; };
class FUN_009EDAA0_Type {
public:
 char pad0[0x10]; unsigned unk10,unk14; char pad18[0x10]; float unk28; char pad2c[0x40]; unsigned unk6c,unk70,unk74,unk78;
 unsigned Add(float,float,unsigned);
 void FUN_009EDB10(unsigned,unsigned,unsigned);
 void FUN_009EF150(float*,float*,float*,int);
};
// Builds vertices and triangles for a segment.
// FUNCTION: 0x009EF150
void FUN_009EDAA0_Type::FUN_009EF150(float* p,float* q,float* r,int mode) {
 SegmentTemps temp; temp.t=0; float den,xx,yy; unsigned a,b,c,d;
 char corner=((char*)r)[0xda] | ((char*)r)[0xd9];
 if (((char*)r)[0xd7]) {
  temp.x=corner?r[14]+p[0]:r[36]; temp.y=corner?r[15]+p[1]:r[37];
  temp.ix=(temp.x-p[0])*q[8]+p[0]; temp.iy=(temp.y-p[1])*q[8]+p[1];
  if (!mode) {
   den=r[50]-r[24]; if (den==0) den=1;
   temp.t=(q[11]-r[24])-q[3]+q[0]; if (den<temp.t) temp.t=den;
   temp.t=(((float)(q[9]-r[24]))+temp.t)/(den*2.0);
   den=r[38]-r[25]; if (den==0) den=1;
   temp.u=((float)((q[9]-r[25])+q[3]-q[0])+(float)(q[11]-r[25]))/(den*2.0);
   xx=p[0]-r[0], yy=p[1]-r[1];
   a=Add(xx+(r[46]-xx)*temp.t,yy+(r[47]-yy)*temp.t,unk10);
  } else {
   a=Add(p[0]-r[0],p[1]-r[1],unk10);
   den=r[38]-r[25]; if (den==0) den=1;
   temp.u=((r[24]+q[3]-q[0])-r[25])/den;
  }
  if (((char*)q)[0x36]) { xx=p[0]-r[2],yy=p[1]-r[3]; b=Add(xx+(r[34]-xx)*temp.u,yy+(r[35]-yy)*temp.u,-1); } else b=a;
  c=((char*)q)[0x38]?Add(temp.ix,temp.iy,unk14):a;
  d=((char*)q)[0x37]?Add(temp.x,temp.y,-1):c;
  if (((char*)q)[0x34] || ((char*)q)[0x35]) { FUN_009EDB10(unk6c,c,a); FUN_009EDB10(unk6c,unk70,c); }
  if (((char*)q)[0x36]) { FUN_009EDB10(unk74,unk6c,a); FUN_009EDB10(unk74,a,b); }
  if (((char*)q)[0x37]) { FUN_009EDB10(unk70,d,c); FUN_009EDB10(unk70,unk78,d); }
  unk6c=a; unk74=b; unk70=c; unk78=d;
  if (corner) { unk70=Add(r[16]+p[0],r[17]+p[1],unk14); unk78=((char*)q)[0x37]?Add(r[18]+p[0],r[19]+p[1],-1):c; }
  if (q[3]-r[25]>(float)(unk28*0.25*0.25)) {
   if (((char*)q)[0x38]) { if (!mode) { xx=p[0]-r[4],yy=p[1]-r[5]; a=Add(xx+(r[46]-xx)*temp.t,yy+(r[47]-yy)*temp.t,unk10); } else a=Add(p[0]-r[4],p[1]-r[5],unk10); }
   unsigned e; if (((char*)q)[0x36]) { xx=p[0]-r[6],yy=p[1]-r[7]; e=Add(xx+(r[34]-xx)*temp.u,yy+(r[35]-yy)*temp.u,-1); } else e=a;
   if (((char*)q)[0x34]) FUN_009EDB10(unk70,a,unk6c);
   if (((char*)q)[0x36]) { FUN_009EDB10(unk6c,a,unk74); FUN_009EDB10(unk74,a,e); }
   unk74=e; unk6c=a;
  }
 } else {
  temp.x=corner?p[0]-r[2]:r[34]; temp.y=corner?p[1]-r[3]:r[35];
  temp.ix=(temp.x-p[0])*q[7]+p[0]; temp.iy=(temp.y-p[1])*q[7]+p[1];
  if (!mode) {
   den=r[51]-r[26]; if (den==0) den=1;
   temp.t=(q[12]-r[26])-q[4]+q[1]; if (den<temp.t) temp.t=den;
   temp.t=((float)(q[10]-r[26])+temp.t)/(den*2.0);
   den=r[39]-r[27]; if (den==0) den=1;
   temp.u=((float)((q[10]-r[27])+q[4]-q[1])+(float)(q[12]-r[27]))/(den*2.0);
   xx=r[12]+p[0], yy=r[13]+p[1]; c=Add(xx+(r[48]-xx)*temp.t,yy+(r[49]-yy)*temp.t,unk14);
  } else { c=Add(r[12]+p[0],r[13]+p[1],unk14); den=r[39]-r[27]; if (den==0) den=1; temp.u=((r[26]+q[4]-q[1])-r[27])/den; }
  if (((char*)q)[0x37]) { xx=r[14]+p[0],yy=r[15]+p[1]; d=Add(xx+(r[36]-xx)*temp.u,yy+(r[37]-yy)*temp.u,-1); } else d=c;
  a=((char*)q)[0x38]?Add(temp.ix,temp.iy,unk10):c;
  b=((char*)q)[0x36]?Add(temp.x,temp.y,-1):a;
  if (((char*)q)[0x34] || ((char*)q)[0x35]) { FUN_009EDB10(unk70,c,a); FUN_009EDB10(unk70,a,unk6c); }
  if (((char*)q)[0x37]) { FUN_009EDB10(unk78,c,unk70); FUN_009EDB10(unk78,d,c); }
  if (((char*)q)[0x36]) { FUN_009EDB10(unk6c,a,b); FUN_009EDB10(unk6c,b,unk74); }
  unk6c=a; unk74=b; unk70=c; unk78=d;
  if (corner) { unk6c=Add(p[0]-r[4],p[1]-r[5],unk10); unk74=((char*)q)[0x36]?Add(p[0]-r[6],p[1]-r[7],-1):a; }
  if (q[4]-r[27]>(float)(unk28*0.25*0.25)) {
   if (((char*)q)[0x38]) { if (!mode) { xx=r[16]+p[0],yy=r[17]+p[1]; c=Add(xx+(r[48]-xx)*temp.t,yy+(r[49]-yy)*temp.t,unk14); } else c=Add(r[16]+p[0],r[17]+p[1],unk14); }
   unsigned e; if (((char*)q)[0x37]) { xx=r[18]+p[0],yy=r[19]+p[1]; e=Add(xx+(r[36]-xx)*temp.u,yy+(r[37]-yy)*temp.u,-1); } else e=c;
   if (((char*)q)[0x35]) FUN_009EDB10(unk6c,unk70,c);
   if (((char*)q)[0x37]) { FUN_009EDB10(unk70,unk78,c); FUN_009EDB10(unk78,e,c); }
   unk70=c; unk78=e;
  }
 }
}

