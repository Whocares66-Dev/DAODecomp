struct GMatrix2D { float m[6]; GMatrix2D& Prepend(const GMatrix2D&); };
struct GRectF { float x1,y1,x2,y2; };
// Transforms a rectangle and limits its dimensions to 32767.
// FUNCTION: 0x009AF720
void FUN_009AF720(GMatrix2D* matrix, const GRectF* rect, GRectF* out) {
 float x=rect->x1, y=rect->y1;
 matrix->m[2] = y*matrix->m[1]+x*matrix->m[0]+matrix->m[2];
 matrix->m[5] = x*(volatile float&)matrix->m[3]+y*matrix->m[4]+matrix->m[5];
 float sx=1.0f;
 float w=rect->x2-rect->x1;
 if (w>32767.0) { sx=w/32767.0f; w=32767.0f; }
 float sy=1.0f;
 float h=rect->y2-rect->y1;
 if (h>32767.0) { sy=h/32767.0f; h=32767.0f; }
 GMatrix2D scale = {sx,0,0,0,sy,0};
 matrix->Prepend(scale);
 out->x1=0; out->y1=0; out->x2=w+0.0f; out->y2=h+0.0f;
}

