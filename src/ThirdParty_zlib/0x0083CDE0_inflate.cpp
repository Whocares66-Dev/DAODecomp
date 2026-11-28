#include <string.h>
#define FAR
#define OF(x) x
#define Z_NULL 0
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_NEED_DICT 2
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR (-3)
#define Z_MEM_ERROR (-4)
#define Z_BUF_ERROR (-5)
#define Z_FINISH 4
#define Z_BLOCK 5
#define Z_DEFLATED 8
typedef unsigned char Bytef;
typedef unsigned uInt;
typedef unsigned long uLong;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf, uInt, uInt);
typedef void (*free_func)(voidpf, voidpf);
struct internal_state;
struct z_stream_s
{
    Bytef *next_in;
    uInt avail_in;
    uLong total_in;
    Bytef *next_out;
    uInt avail_out;
    uLong total_out;
    char *msg;
    internal_state *state;
    alloc_func zalloc;
    free_func zfree;
    voidpf opaque;
    int data_type;
    uLong adler, reserved;
};
typedef z_stream_s z_stream;
typedef z_stream *z_streamp;
struct gz_header
{
    int text;
    uLong time;
    int xflags, os;
    Bytef *extra;
    uInt extra_len, extra_max;
    Bytef *name;
    uInt name_max;
    Bytef *comment;
    uInt comm_max;
    int hcrc, done;
};
typedef gz_header *gz_headerp;
extern unsigned long crc32(unsigned long, const unsigned char *, unsigned);
extern unsigned long adler32(unsigned long, const unsigned char *, unsigned);
/* inftrees.h -- header to use inftrees.c
 * Copyright (C) 1995-2005 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

/* WARNING: this file should *not* be used by applications. It is
   part of the implementation of the compression library and is
   subject to change. Applications should only use zlib.h.
 */

/* Structure for decoding tables.  Each entry provides either the
   information needed to do the operation requested by the code that
   indexed that table entry, or it provides a pointer to another
   table that indexes more bits of the code.  op indicates whether
   the entry is a pointer to another table, a literal, a length or
   distance, an end-of-block, or an invalid code.  For a table
   pointer, the low four bits of op is the number of index bits of
   that table.  For a length or distance, the low four bits of op
   is the number of extra bits to get after the code.  bits is
   the number of bits in this code or part of the code to drop off
   of the bit buffer.  val is the actual byte to output in the case
   of a literal, the base length or distance, or the offset from
   the current table to the next table.  Each entry is four bytes. */
typedef struct
{
    unsigned char op;   /* operation, extra bits, table bits */
    unsigned char bits; /* bits in this part of the code */
    unsigned short val; /* offset in table or code value */
} code;

/* op values as set by inflate_table():
    00000000 - literal
    0000tttt - table link, tttt != 0 is the number of table index bits
    0001eeee - length or distance, eeee is the number of extra bits
    01100000 - end of block
    01000000 - invalid code
 */

/* Maximum size of dynamic tree.  The maximum found in a long but non-
   exhaustive search was 1444 code structures (852 for length/literals
   and 592 for distances, the latter actually the result of an
   exhaustive search).  The true maximum is not known, but the value
   below is more than safe. */
#define ENOUGH 2048
#define MAXD 592

/* Type of code to build for inftable() */
typedef enum
{
    CODES,
    LENS,
    DISTS
} codetype;

extern int inflate_table OF((codetype type, unsigned short FAR *lens, unsigned codes, code FAR * FAR * table,
                             unsigned FAR *bits, unsigned short FAR *work));

/* inflate.h -- internal inflate state definition
 * Copyright (C) 1995-2004 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

/* WARNING: this file should *not* be used by applications. It is
   part of the implementation of the compression library and is
   subject to change. Applications should only use zlib.h.
 */

/* define NO_GZIP when compiling if you want to disable gzip header and
   trailer decoding by inflate().  NO_GZIP would be used to avoid linking in
   the crc code when it is not needed.  For shared libraries, gzip decoding
   should be left enabled. */
#ifndef NO_GZIP
#define GUNZIP
#endif

/* Possible inflate modes between inflate() calls */
typedef enum
{
    HEAD,     /* i: waiting for magic header */
    FLAGS,    /* i: waiting for method and flags (gzip) */
    TIME,     /* i: waiting for modification time (gzip) */
    OS,       /* i: waiting for extra flags and operating system (gzip) */
    EXLEN,    /* i: waiting for extra length (gzip) */
    EXTRA,    /* i: waiting for extra bytes (gzip) */
    NAME,     /* i: waiting for end of file name (gzip) */
    COMMENT,  /* i: waiting for end of comment (gzip) */
    HCRC,     /* i: waiting for header crc (gzip) */
    DICTID,   /* i: waiting for dictionary check value */
    DICT,     /* waiting for inflateSetDictionary() call */
    TYPE,     /* i: waiting for type bits, including last-flag bit */
    TYPEDO,   /* i: same, but skip check to exit inflate on new block */
    STORED,   /* i: waiting for stored size (length and complement) */
    COPY,     /* i/o: waiting for input or output to copy stored block */
    TABLE,    /* i: waiting for dynamic block table lengths */
    LENLENS,  /* i: waiting for code length code lengths */
    CODELENS, /* i: waiting for length/lit and distance code lengths */
    LEN,      /* i: waiting for length/lit code */
    LENEXT,   /* i: waiting for length extra bits */
    DIST,     /* i: waiting for distance code */
    DISTEXT,  /* i: waiting for distance extra bits */
    MATCH,    /* o: waiting for output space to copy string */
    LIT,      /* o: waiting for output space to write literal */
    CHECK,    /* i: waiting for 32-bit check value */
    LENGTH,   /* i: waiting for 32-bit length (gzip) */
    DONE,     /* finished check, done -- remain here until reset */
    BAD,      /* got a data error -- remain here until reset */
    MEM,      /* got an inflate() memory error -- remain here until reset */
    SYNC      /* looking for synchronization bytes to restart inflate() */
} inflate_mode;

/*
    State transitions between above modes -

    (most modes can go to the BAD or MEM mode -- not shown for clarity)

    Process header:
        HEAD -> (gzip) or (zlib)
        (gzip) -> FLAGS -> TIME -> OS -> EXLEN -> EXTRA -> NAME
        NAME -> COMMENT -> HCRC -> TYPE
        (zlib) -> DICTID or TYPE
        DICTID -> DICT -> TYPE
    Read deflate blocks:
            TYPE -> STORED or TABLE or LEN or CHECK
            STORED -> COPY -> TYPE
            TABLE -> LENLENS -> CODELENS -> LEN
    Read deflate codes:
                LEN -> LENEXT or LIT or TYPE
                LENEXT -> DIST -> DISTEXT -> MATCH -> LEN
                LIT -> LEN
    Process trailer:
        CHECK -> LENGTH -> DONE
 */

/* state maintained between inflate() calls.  Approximately 7K bytes. */
struct inflate_state
{
    inflate_mode mode;         /* current inflate mode */
    int last;                  /* true if processing last block */
    int wrap;                  /* bit 0 true for zlib, bit 1 true for gzip */
    int havedict;              /* true if dictionary provided */
    int flags;                 /* gzip header method and flags (0 if zlib) */
    unsigned dmax;             /* zlib header max distance (INFLATE_STRICT) */
    unsigned long check;       /* protected copy of check value */
    unsigned long total;       /* protected copy of output count */
    gz_headerp head;           /* where to save gzip header information */
                               /* sliding window */
    unsigned wbits;            /* log base 2 of requested window size */
    unsigned wsize;            /* window size or zero if not using window */
    unsigned whave;            /* valid bytes in the window */
    unsigned write;            /* window write index */
    unsigned char FAR *window; /* allocated sliding window, if needed */
                               /* bit accumulator */
    unsigned long hold;        /* input bit accumulator */
    unsigned bits;             /* number of bits in "in" */
                               /* for string and stored block copying */
    unsigned length;           /* literal or length of data to copy */
    unsigned offset;           /* distance back to copy string from */
                               /* for table and code decoding */
    unsigned extra;            /* extra bits needed */
                               /* fixed and dynamic code tables */
    code const FAR *lencode;   /* starting table for length/literal codes */
    code const FAR *distcode;  /* starting table for distance codes */
    unsigned lenbits;          /* index bits for lencode */
    unsigned distbits;         /* index bits for distcode */
                               /* dynamic table building */
    unsigned ncode;            /* number of code length code lengths */
    unsigned nlen;             /* number of length code lengths */
    unsigned ndist;            /* number of distance code lengths */
    unsigned have;             /* number of code lengths in lens[] */
    code FAR *next;            /* next available space in codes[] */
    unsigned short lens[320];  /* temporary storage for code lengths */
    unsigned short work[288];  /* work area for code table building */
    code codes[ENOUGH];        /* space for code tables */
};

#define Tracev(x) ((void)0)
#define Tracevv(x) ((void)0)
#define zmemcpy memcpy
extern const code DAT_00B29A28[512];
extern const code DAT_00B2A228[32];
static void fixedtables(inflate_state *state)
{
    state->lencode = DAT_00B29A28;
    state->lenbits = 9;
    state->distcode = DAT_00B2A228;
    state->distbits = 5;
}

static int updatewindow(z_streamp strm, unsigned out)
{
    struct inflate_state FAR *state;
    unsigned copy, dist;

    state = (struct inflate_state FAR *)strm->state;

    /* if it hasn't been done already, allocate space for the window */
    if (state->window == Z_NULL)
    {
        state->window = (unsigned char FAR *)strm->zalloc(strm->opaque, 1U << state->wbits, sizeof(unsigned char));
        if (state->window == Z_NULL)
            return 1;
    }

    /* if window not in use yet, initialize */
    if (state->wsize == 0)
    {
        state->wsize = 1U << state->wbits;
        state->write = 0;
        state->whave = 0;
    }

    /* copy state->wsize or less output bytes into the circular window */
    copy = out - strm->avail_out;
    if (copy >= state->wsize)
    {
        zmemcpy(state->window, strm->next_out - state->wsize, state->wsize);
        state->write = 0;
        state->whave = state->wsize;
    }
    else
    {
        dist = state->wsize - state->write;
        if (dist > copy)
            dist = copy;
        zmemcpy(state->window + state->write, strm->next_out - copy, dist);
        copy -= dist;
        if (copy)
        {
            zmemcpy(state->window, strm->next_out - copy, copy);
            state->write = copy;
            state->whave = state->wsize;
        }
        else
        {
            state->write += dist;
            if (state->write == state->wsize)
                state->write = 0;
            if (state->whave < state->wsize)
                state->whave += dist;
        }
    }
    return 0;
}

extern void inflate_fast(z_streamp, unsigned);
/* Macros for inflate(): */

/* check function to use adler32() for zlib or crc32() for gzip */
#ifdef GUNZIP
#define UPDATE(check, buf, len) (state->flags ? crc32(check, buf, len) : adler32(check, buf, len))
#else
#define UPDATE(check, buf, len) adler32(check, buf, len)
#endif

/* check macros for header crc */
#ifdef GUNZIP
#define CRC2(check, word)                                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        hbuf[0] = (unsigned char)(word);                                                                               \
        hbuf[1] = (unsigned char)((word) >> 8);                                                                        \
        check = crc32(check, hbuf, 2);                                                                                 \
    } while (0)

#define CRC4(check, word)                                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        hbuf[0] = (unsigned char)(word);                                                                               \
        hbuf[1] = (unsigned char)((word) >> 8);                                                                        \
        hbuf[2] = (unsigned char)((word) >> 16);                                                                       \
        hbuf[3] = (unsigned char)((word) >> 24);                                                                       \
        check = crc32(check, hbuf, 4);                                                                                 \
    } while (0)
#endif

/* Load registers with state in inflate() for speed */
#define LOAD()                                                                                                         \
    do                                                                                                                 \
    {                                                                                                                  \
        put = strm->next_out;                                                                                          \
        left = strm->avail_out;                                                                                        \
        next = strm->next_in;                                                                                          \
        have = strm->avail_in;                                                                                         \
        hold = state->hold;                                                                                            \
        bits = state->bits;                                                                                            \
    } while (0)

/* Restore state from registers in inflate() */
#define RESTORE()                                                                                                      \
    do                                                                                                                 \
    {                                                                                                                  \
        strm->next_out = put;                                                                                          \
        strm->avail_out = left;                                                                                        \
        strm->next_in = next;                                                                                          \
        strm->avail_in = have;                                                                                         \
        state->hold = hold;                                                                                            \
        state->bits = bits;                                                                                            \
    } while (0)

/* Clear the input bit accumulator */
#define INITBITS()                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        hold = 0;                                                                                                      \
        bits = 0;                                                                                                      \
    } while (0)

/* Get a byte of input into the bit accumulator, or return from inflate()
   if there is no input available. */
#define PULLBYTE()                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        if (have == 0)                                                                                                 \
            goto inf_leave;                                                                                            \
        have--;                                                                                                        \
        hold += (unsigned long)(*next++) << bits;                                                                      \
        bits += 8;                                                                                                     \
    } while (0)

/* Assure that there are at least n bits in the bit accumulator.  If there is
   not enough available input to do that, then return from inflate(). */
#define NEEDBITS(n)                                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        while (bits < (unsigned)(n))                                                                                   \
            PULLBYTE();                                                                                                \
    } while (0)

/* Return the low n bits of the bit accumulator (n < 16) */
#define BITS(n) ((unsigned)hold & ((1U << (n)) - 1))

/* Remove n bits from the bit accumulator */
#define DROPBITS(n)                                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        hold >>= (n);                                                                                                  \
        bits -= (unsigned)(n);                                                                                         \
    } while (0)

/* Remove zero to seven bits as needed to go to a byte boundary */
#define BYTEBITS()                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        hold >>= bits & 7;                                                                                             \
        bits -= bits & 7;                                                                                              \
    } while (0)

/* Reverse the bytes in a 32-bit value */
#define REVERSE(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

// FUNCTION: 0x0083CDE0
int __cdecl inflate(z_streamp strm, int flush)
{
    struct inflate_state FAR *state;
    unsigned char FAR *next; /* next input */
    unsigned char FAR *put;  /* next output */
    unsigned have, left;     /* available input and output */
    unsigned long hold;      /* bit buffer */
    unsigned bits;           /* bits in bit buffer */
    unsigned in, out;        /* save starting available input and output */
    unsigned copy;           /* number of stored or match bytes to copy */
    unsigned char FAR *from; /* where to copy match bytes from */
    code here;               /* current decoding table entry */
    code last;               /* parent table entry */
    unsigned len;            /* length to copy for repeats, bits to drop */
    int ret;                 /* return code */
#ifdef GUNZIP
    unsigned char hbuf[4]; /* buffer for gzip header crc calculation */
#endif
    static const unsigned short order[19] = /* permutation of code lengths */
        {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

    if (strm == Z_NULL || strm->state == Z_NULL || strm->next_out == Z_NULL ||
        (strm->next_in == Z_NULL && strm->avail_in != 0))
        return Z_STREAM_ERROR;

    state = (struct inflate_state FAR *)strm->state;
    if (state->mode == TYPE)
        state->mode = TYPEDO; /* skip check */
    LOAD();
    in = have;
    out = left;
    ret = Z_OK;
    for (;;)
        switch (state->mode)
        {
        case HEAD:
            if (state->wrap == 0)
            {
                state->mode = TYPEDO;
                break;
            }
            NEEDBITS(16);
#ifdef GUNZIP
            if ((state->wrap & 2) && hold == 0x8b1f)
            { /* gzip header */
                state->check = crc32(0L, Z_NULL, 0);
                CRC2(state->check, hold);
                INITBITS();
                state->mode = FLAGS;
                break;
            }
            state->flags = 0; /* expect zlib header */
            if (state->head != Z_NULL)
                state->head->done = -1;
            if (!(state->wrap & 1) || /* check if zlib header allowed */
#else
            if (
#endif
                ((BITS(8) << 8) + (hold >> 8)) % 31)
            {
                strm->msg = (char *)"incorrect header check";
                state->mode = BAD;
                break;
            }
            if (BITS(4) != Z_DEFLATED)
            {
                strm->msg = (char *)"unknown compression method";
                state->mode = BAD;
                break;
            }
            DROPBITS(4);
            len = BITS(4) + 8;
            if (len > state->wbits)
            {
                strm->msg = (char *)"invalid window size";
                state->mode = BAD;
                break;
            }
            state->dmax = 1U << len;
            Tracev((stderr, "inflate:   zlib header ok\n"));
            strm->adler = state->check = adler32(0L, Z_NULL, 0);
            state->mode = hold & 0x200 ? DICTID : TYPE;
            INITBITS();
            break;
#ifdef GUNZIP
        case FLAGS:
            NEEDBITS(16);
            state->flags = (int)(hold);
            if ((state->flags & 0xff) != Z_DEFLATED)
            {
                strm->msg = (char *)"unknown compression method";
                state->mode = BAD;
                break;
            }
            if (state->flags & 0xe000)
            {
                strm->msg = (char *)"unknown header flags set";
                state->mode = BAD;
                break;
            }
            if (state->head != Z_NULL)
                state->head->text = (int)((hold >> 8) & 1);
            if (state->flags & 0x0200)
                CRC2(state->check, hold);
            INITBITS();
            state->mode = TIME;
        case TIME:
            NEEDBITS(32);
            if (state->head != Z_NULL)
                state->head->time = hold;
            if (state->flags & 0x0200)
                CRC4(state->check, hold);
            INITBITS();
            state->mode = OS;
        case OS:
            NEEDBITS(16);
            if (state->head != Z_NULL)
            {
                state->head->xflags = (int)(hold & 0xff);
                state->head->os = (int)(hold >> 8);
            }
            if (state->flags & 0x0200)
                CRC2(state->check, hold);
            INITBITS();
            state->mode = EXLEN;
        case EXLEN:
            if (state->flags & 0x0400)
            {
                NEEDBITS(16);
                state->length = (unsigned)(hold);
                if (state->head != Z_NULL)
                    state->head->extra_len = (unsigned)hold;
                if (state->flags & 0x0200)
                    CRC2(state->check, hold);
                INITBITS();
            }
            else if (state->head != Z_NULL)
                state->head->extra = Z_NULL;
            state->mode = EXTRA;
        case EXTRA:
            if (state->flags & 0x0400)
            {
                copy = state->length;
                if (copy > have)
                    copy = have;
                if (copy)
                {
                    if (state->head != Z_NULL && state->head->extra != Z_NULL)
                    {
                        len = state->head->extra_len - state->length;
                        zmemcpy(state->head->extra + len, next,
                                len + copy > state->head->extra_max ? state->head->extra_max - len : copy);
                    }
                    if (state->flags & 0x0200)
                        state->check = crc32(state->check, next, copy);
                    have -= copy;
                    next += copy;
                    state->length -= copy;
                }
                if (state->length)
                    goto inf_leave;
            }
            state->length = 0;
            state->mode = NAME;
        case NAME:
            if (state->flags & 0x0800)
            {
                if (have == 0)
                    goto inf_leave;
                copy = 0;
                do
                {
                    len = (unsigned)(next[copy++]);
                    if (state->head != Z_NULL && state->head->name != Z_NULL && state->length < state->head->name_max)
                        state->head->name[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200)
                    state->check = crc32(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len)
                    goto inf_leave;
            }
            else if (state->head != Z_NULL)
                state->head->name = Z_NULL;
            state->length = 0;
            state->mode = COMMENT;
        case COMMENT:
            if (state->flags & 0x1000)
            {
                if (have == 0)
                    goto inf_leave;
                copy = 0;
                do
                {
                    len = (unsigned)(next[copy++]);
                    if (state->head != Z_NULL && state->head->comment != Z_NULL &&
                        state->length < state->head->comm_max)
                        state->head->comment[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200)
                    state->check = crc32(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len)
                    goto inf_leave;
            }
            else if (state->head != Z_NULL)
                state->head->comment = Z_NULL;
            state->mode = HCRC;
        case HCRC:
            if (state->flags & 0x0200)
            {
                NEEDBITS(16);
                if (hold != (state->check & 0xffff))
                {
                    strm->msg = (char *)"header crc mismatch";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            if (state->head != Z_NULL)
            {
                state->head->hcrc = (int)((state->flags >> 9) & 1);
                state->head->done = 1;
            }
            strm->adler = state->check = crc32(0L, Z_NULL, 0);
            state->mode = TYPE;
            break;
#endif
        case DICTID:
            NEEDBITS(32);
            strm->adler = state->check = REVERSE(hold);
            INITBITS();
            state->mode = DICT;
        case DICT:
            if (state->havedict == 0)
            {
                RESTORE();
                return Z_NEED_DICT;
            }
            strm->adler = state->check = adler32(0L, Z_NULL, 0);
            state->mode = TYPE;
        case TYPE:
            if (flush == Z_BLOCK)
                goto inf_leave;
        case TYPEDO:
            if (state->last)
            {
                BYTEBITS();
                state->mode = CHECK;
                break;
            }
            NEEDBITS(3);
            state->last = BITS(1);
            DROPBITS(1);
            switch (BITS(2))
            {
            case 0: /* stored block */
                Tracev((stderr, "inflate:     stored block%s\n", state->last ? " (last)" : ""));
                state->mode = STORED;
                break;
            case 1: /* fixed block */
                fixedtables(state);
                Tracev((stderr, "inflate:     fixed codes block%s\n", state->last ? " (last)" : ""));
                state->mode = LEN; /* decode codes */
                break;
            case 2: /* dynamic block */
                Tracev((stderr, "inflate:     dynamic codes block%s\n", state->last ? " (last)" : ""));
                state->mode = TABLE;
                break;
            case 3:
                strm->msg = (char *)"invalid block type";
                state->mode = BAD;
            }
            DROPBITS(2);
            break;
        case STORED:
            BYTEBITS(); /* go to byte boundary */
            NEEDBITS(32);
            if ((hold & 0xffff) != ((hold >> 16) ^ 0xffff))
            {
                strm->msg = (char *)"invalid stored block lengths";
                state->mode = BAD;
                break;
            }
            state->length = (unsigned)hold & 0xffff;
            Tracev((stderr, "inflate:       stored length %u\n", state->length));
            INITBITS();
            state->mode = COPY;
        case COPY:
            copy = state->length;
            if (copy)
            {
                if (copy > have)
                    copy = have;
                if (copy > left)
                    copy = left;
                if (copy == 0)
                    goto inf_leave;
                zmemcpy(put, next, copy);
                have -= copy;
                next += copy;
                left -= copy;
                put += copy;
                state->length -= copy;
                break;
            }
            Tracev((stderr, "inflate:       stored end\n"));
            state->mode = TYPE;
            break;
        case TABLE:
            NEEDBITS(14);
            state->nlen = BITS(5) + 257;
            DROPBITS(5);
            state->ndist = BITS(5) + 1;
            DROPBITS(5);
            state->ncode = BITS(4) + 4;
            DROPBITS(4);
#ifndef PKZIP_BUG_WORKAROUND
            if (state->nlen > 286 || state->ndist > 30)
            {
                strm->msg = (char *)"too many length or distance symbols";
                state->mode = BAD;
                break;
            }
#endif
            Tracev((stderr, "inflate:       table sizes ok\n"));
            state->have = 0;
            state->mode = LENLENS;
        case LENLENS:
            while (state->have < state->ncode)
            {
                NEEDBITS(3);
                state->lens[order[state->have++]] = (unsigned short)BITS(3);
                DROPBITS(3);
            }
            while (state->have < 19)
                state->lens[order[state->have++]] = 0;
            state->next = state->codes;
            state->lencode = (code const FAR *)(state->next);
            state->lenbits = 7;
            ret = inflate_table(CODES, state->lens, 19, &(state->next), &(state->lenbits), state->work);
            if (ret)
            {
                strm->msg = (char *)"invalid code lengths set";
                state->mode = BAD;
                break;
            }
            Tracev((stderr, "inflate:       code lengths ok\n"));
            state->have = 0;
            state->mode = CODELENS;
        case CODELENS:
            while (state->have < state->nlen + state->ndist)
            {
                for (;;)
                {
                    here = state->lencode[BITS(state->lenbits)];
                    if ((unsigned)(here.bits) <= bits)
                        break;
                    PULLBYTE();
                }
                if (here.val < 16)
                {
                    NEEDBITS(here.bits);
                    DROPBITS(here.bits);
                    state->lens[state->have++] = here.val;
                }
                else
                {
                    if (here.val == 16)
                    {
                        NEEDBITS(here.bits + 2);
                        DROPBITS(here.bits);
                        if (state->have == 0)
                        {
                            strm->msg = (char *)"invalid bit length repeat";
                            state->mode = BAD;
                            break;
                        }
                        len = state->lens[state->have - 1];
                        copy = 3 + BITS(2);
                        DROPBITS(2);
                    }
                    else if (here.val == 17)
                    {
                        NEEDBITS(here.bits + 3);
                        DROPBITS(here.bits);
                        len = 0;
                        copy = 3 + BITS(3);
                        DROPBITS(3);
                    }
                    else
                    {
                        NEEDBITS(here.bits + 7);
                        DROPBITS(here.bits);
                        len = 0;
                        copy = 11 + BITS(7);
                        DROPBITS(7);
                    }
                    if (state->have + copy > state->nlen + state->ndist)
                    {
                        strm->msg = (char *)"invalid bit length repeat";
                        state->mode = BAD;
                        break;
                    }
                    while (copy--)
                        state->lens[state->have++] = (unsigned short)len;
                }
            }

            /* handle error breaks in while */
            if (state->mode == BAD)
                break;

            /* build code tables */
            state->next = state->codes;
            state->lencode = (code const FAR *)(state->next);
            state->lenbits = 9;
            ret = inflate_table(LENS, state->lens, state->nlen, &(state->next), &(state->lenbits), state->work);
            if (ret)
            {
                strm->msg = (char *)"invalid literal/lengths set";
                state->mode = BAD;
                break;
            }
            state->distcode = (code const FAR *)(state->next);
            state->distbits = 6;
            ret = inflate_table(DISTS, state->lens + state->nlen, state->ndist, &(state->next), &(state->distbits),
                                state->work);
            if (ret)
            {
                strm->msg = (char *)"invalid distances set";
                state->mode = BAD;
                break;
            }
            Tracev((stderr, "inflate:       codes ok\n"));
            state->mode = LEN;
        case LEN:
            if (have >= 6 && left >= 258)
            {
                RESTORE();
                inflate_fast(strm, out);
                LOAD();
                break;
            }
            for (;;)
            {
                here = state->lencode[BITS(state->lenbits)];
                if ((unsigned)(here.bits) <= bits)
                    break;
                PULLBYTE();
            }
            if (here.op && (here.op & 0xf0) == 0)
            {
                last = here;
                for (;;)
                {
                    here = state->lencode[last.val + (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + here.bits) <= bits)
                        break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(here.bits);
            state->length = (unsigned)here.val;
            if ((int)(here.op) == 0)
            {
                Tracevv((stderr,
                         here.val >= 0x20 && here.val < 0x7f ? "inflate:         literal '%c'\n"
                                                             : "inflate:         literal 0x%02x\n",
                         here.val));
                state->mode = LIT;
                break;
            }
            if (here.op & 32)
            {
                Tracevv((stderr, "inflate:         end of block\n"));
                state->mode = TYPE;
                break;
            }
            if (here.op & 64)
            {
                strm->msg = (char *)"invalid literal/length code";
                state->mode = BAD;
                break;
            }
            state->extra = (unsigned)(here.op) & 15;
            state->mode = LENEXT;
        case LENEXT:
            if (state->extra)
            {
                NEEDBITS(state->extra);
                state->length += BITS(state->extra);
                DROPBITS(state->extra);
            }
            Tracevv((stderr, "inflate:         length %u\n", state->length));
            state->mode = DIST;
        case DIST:
            for (;;)
            {
                here = state->distcode[BITS(state->distbits)];
                if ((unsigned)(here.bits) <= bits)
                    break;
                PULLBYTE();
            }
            if ((here.op & 0xf0) == 0)
            {
                last = here;
                for (;;)
                {
                    here = state->distcode[last.val + (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + here.bits) <= bits)
                        break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(here.bits);
            if (here.op & 64)
            {
                strm->msg = (char *)"invalid distance code";
                state->mode = BAD;
                break;
            }
            state->offset = (unsigned)here.val;
            state->extra = (unsigned)(here.op) & 15;
            state->mode = DISTEXT;
        case DISTEXT:
            if (state->extra)
            {
                NEEDBITS(state->extra);
                state->offset += BITS(state->extra);
                DROPBITS(state->extra);
            }
#ifdef INFLATE_STRICT
            if (state->offset > state->dmax)
            {
                strm->msg = (char *)"invalid distance too far back";
                state->mode = BAD;
                break;
            }
#endif
            if (state->offset > state->whave + out - left)
            {
                strm->msg = (char *)"invalid distance too far back";
                state->mode = BAD;
                break;
            }
            Tracevv((stderr, "inflate:         distance %u\n", state->offset));
            state->mode = MATCH;
        case MATCH:
            if (left == 0)
                goto inf_leave;
            copy = out - left;
            if (state->offset > copy)
            { /* copy from window */
                copy = state->offset - copy;
                if (copy > state->write)
                {
                    copy -= state->write;
                    from = state->window + (state->wsize - copy);
                }
                else
                    from = state->window + (state->write - copy);
                if (copy > state->length)
                    copy = state->length;
            }
            else
            { /* copy from output */
                from = put - state->offset;
                copy = state->length;
            }
            if (copy > left)
                copy = left;
            left -= copy;
            state->length -= copy;
            do
            {
                *put++ = *from++;
            } while (--copy);
            if (state->length == 0)
                state->mode = LEN;
            break;
        case LIT:
            if (left == 0)
                goto inf_leave;
            *put++ = (unsigned char)(state->length);
            left--;
            state->mode = LEN;
            break;
        case CHECK:
            if (state->wrap)
            {
                NEEDBITS(32);
                out -= left;
                strm->total_out += out;
                state->total += out;
                if (out)
                    strm->adler = state->check = UPDATE(state->check, put - out, out);
                out = left;
                if ((
#ifdef GUNZIP
                        state->flags ? hold :
#endif
                                     REVERSE(hold)) != state->check)
                {
                    strm->msg = (char *)"incorrect data check";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
                Tracev((stderr, "inflate:   check matches trailer\n"));
            }
#ifdef GUNZIP
            state->mode = LENGTH;
        case LENGTH:
            if (state->wrap && state->flags)
            {
                NEEDBITS(32);
                if (hold != (state->total & 0xffffffffUL))
                {
                    strm->msg = (char *)"incorrect length check";
                    state->mode = BAD;
                    break;
                }
                INITBITS();
                Tracev((stderr, "inflate:   length matches trailer\n"));
            }
#endif
            state->mode = DONE;
        case DONE:
            ret = Z_STREAM_END;
            goto inf_leave;
        case BAD:
            ret = Z_DATA_ERROR;
            goto inf_leave;
        case MEM:
            return Z_MEM_ERROR;
        case SYNC:
        default:
            return Z_STREAM_ERROR;
        }

    /*
       Return from inflate(), updating the total counts and the check value.
       If there was no progress during the inflate() call, return a buffer
       error.  Call updatewindow() to create and/or update the window state.
       Note: a memory error from inflate() is non-recoverable.
     */
inf_leave:
    RESTORE();
    if (state->wsize || (state->mode < CHECK && out != strm->avail_out))
        if (updatewindow(strm, out))
        {
            state->mode = MEM;
            return Z_MEM_ERROR;
        }
    in -= strm->avail_in;
    out -= strm->avail_out;
    strm->total_in += in;
    strm->total_out += out;
    state->total += out;
    if (state->wrap && out)
        strm->adler = state->check = UPDATE(state->check, strm->next_out - out, out);
    strm->data_type = state->bits + (state->last ? 64 : 0) + (state->mode == TYPE ? 128 : 0);
    if (((in == 0 && out == 0) || flush == Z_FINISH) && ret == Z_OK)
        ret = Z_BUF_ERROR;
    return ret;
}
