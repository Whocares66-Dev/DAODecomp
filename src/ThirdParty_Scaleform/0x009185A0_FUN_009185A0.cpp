struct Third;
struct Second { int pad0[7]; Third* unk1C; };
struct First { int pad0[4]; Second* unk10; };
struct GFxMovieDefImpl { int pad0[7]; First* unk1C; void vfunction13(); };
struct Third { void FUN_009172D0(); };

// FUNCTION: 0x009185A0
void GFxMovieDefImpl::vfunction13()
{
    unk1C->unk10->unk1C->FUN_009172D0();
}
