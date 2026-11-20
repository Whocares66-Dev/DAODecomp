struct Stream { void FUN_0098D690(unsigned, unsigned); };
struct Owner { int pad[4]; Stream* stream; void FUN_00920660(unsigned, unsigned); };
// Forwards a bounded range to the wrapped stream.
// FUNCTION: 0x00920660
void Owner::FUN_00920660(unsigned start, unsigned end) {
unsigned n; if (end >= start) n=end-start; else n=0; stream->FUN_0098D690(start,n);
}
