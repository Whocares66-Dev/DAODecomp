namespace DirtySDK { int ds_stricmp(const char*, const char*); }
struct Entry { char a[0x100]; char b[0x40]; char c[0x10]; char d[0x28]; int n178; char pad17c[4]; int n180; int n184; char pad188[4]; int n18c; };
struct Context { char pad[0x62e90]; unsigned sort; int direction; };
// Compares two records using the selected sort field and direction.
// FUNCTION: 0x00A1C780
int FUN_00A1C780(Context* ctx, Entry* a, Entry* b) {
 int result;
 switch (ctx->sort) {
 case 0: result = DirtySDK::ds_stricmp(b->a, a->a); break;
 case 1: result = DirtySDK::ds_stricmp(b->b, a->b); break;
 case 2: result = DirtySDK::ds_stricmp(b->c, a->c); break;
 case 3: result = b->n180 - a->n180; break;
 case 4: result = b->n18c - a->n18c; break;
 case 5: result = b->n178 - a->n178; break;
 case 7: result = DirtySDK::ds_stricmp(b->d, a->d); break;
 case 6: result = a->n184 - b->n184; break;
 default: result = 0; break;
 }
 return ctx->direction * result;
}

