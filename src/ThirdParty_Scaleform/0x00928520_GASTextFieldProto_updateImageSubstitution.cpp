// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include <windows.h>
#include <new>
#include "GFxTextImageDesc.h" // verified class header (tools/adopt.py)
struct TypeObject;
struct TypeVtable
{
    void *a;
    void *b;
    int(__thiscall *getType)(TypeObject *);
};
struct TypeObject
{
    TypeVtable *vtable;
};
struct GASEnvironment;
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct StringData
{
    char *text;
    int unk4;
    volatile LONG refs;
};
struct Object
{
    StringData *data;
    Object *FUN_0090F2A0(const char *);
    void FUN_00926AA0(const char *);
};
struct Container
{
    void FUN_009936E0(GFxTextImageDesc *);
};
struct GFxObj
{
    char pad[0x14e];
    unsigned char flags;
    Container *FUN_009284E0();
};
struct FUN_00926EC0_Object
{
    GFxTextImageDesc **FUN_00926EC0(Object *);
};
struct Interface
{
    char pad[0x9c];
    GFxObj *text;
    char padA0[0x50];
    FUN_00926EC0_Object *substitutions;
    void FUN_00926AA0(const char *);
};
void __fastcall FUN_0091FE10(Interface *);
struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject *);
struct ImageObject
{
    char pad[0x10];
    TypeObject type;
    char pad14[0x1c];
    GFxImageResource *resource;
};
struct Value
{
    unsigned char type;
    char pad[3];
    unsigned char data;
    void FUN_00983360();
    ImageObject *FUN_00983120(GASEnvironment *);
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int);
};
struct Args
{
    int unk0;
    Value *result;
    TypeObject *object;
    int pad[3];
    GASEnvironment *env;
    int count;
    Value *FUN_00983430(unsigned);
};
class GASTextFieldProto
{
  public:
    static void updateImageSubstitution(Args *);
};
// FUNCTION: 0x00928520
void GASTextFieldProto::updateImageSubstitution(Args *args)
{
    Value *result = args->result;
    result->FUN_00983360();
    result->type = 2;
    result->data = 0;
    if (args->object && args->object->vtable->getType(args->object) == 4)
    {
        Interface *field = args->object ? (Interface *)((char *)args->object - 0x6c) : 0;
        if (args->count >= 1)
        {
            RefObj *str;
            args->FUN_00983430(0)->FUN_00983980(&str, args->env, -1);
            if (field->substitutions)
            {
                Object key;
                key.FUN_0090F2A0(*(char **)str);
                GFxTextImageDesc **found = field->substitutions->FUN_00926EC0(&key);
                StringData *data = key.data;
                if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
                    GMemory::Free(data);
                if (found)
                {
                    GFxTextImageDesc *desc = *found;
                    if (args->count >= 2)
                    {
                        if (args->FUN_00983430(1)->type == 1 || args->FUN_00983430(1)->type == 0)
                        {
                            Container *c = field->text->FUN_009284E0();
                            if (c)
                            {
                                c->FUN_009936E0(desc);
                                field->text->flags |= 2;
                                field->FUN_00926AA0(*(char **)str);
                                FUN_0091FE10(field);
                            }
                        }
                        else
                        {
                            ImageObject *image = args->FUN_00983430(1)->FUN_00983120(args->env);
                            if (image && image->type.vtable->getType(&image->type) == 0x1a)
                            {
                                GFxImageResource *resource = image->resource;
                                GFxShapeWithStyles *shape = (GFxShapeWithStyles *)GMemory::Alloc(0x88);
                                if (shape)
                                    shape = ::new (shape) GFxShapeWithStyles(0x1fe2);
                                else
                                    shape = 0;
                                shape->SetToImage(resource, true);
                                if (shape)
                                    shape->AddRef();
                                GFxShapeWithStyles *&descShape =
                                    reinterpret_cast<GFxShapeWithStyles *&>(desc->pImageShape);
                                if (descShape)
                                    FUN_00948990((RefCountedObject *)descShape);
                                descShape = shape;
                                FUN_0091FE10(field);
                                if (shape)
                                    FUN_00948990((RefCountedObject *)shape);
                            }
                        }
                    }
                }
            }
            RefObj *temp = str;
            --temp->refs;
            if (temp->refs == 0)
                temp->FUN_009802B0();
        }
    }
}
