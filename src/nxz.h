/* ============================================================
 * NexZip — portable high-ratio archiver (v1.0)
 * Public header: shared types & API
 * ============================================================ */
#ifndef NXZ_H
#define NXZ_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int64_t  s64;

/* ---- format constants ---- */
#define NXZ_VERSION        1
#define NXZ_HEADER_SIZE    128
#define NXZ_TRAILER_SIZE   16
#define NXZ_MAX_PATH_UTF8  4096

/* methods */
#define NXZ_M_STORE 0
#define NXZ_M_ZSTD  1
#define NXZ_M_LZMA  2

/* header flags */
#define NXZ_F_SOLID  1
#define NXZ_F_STORED 2
#define NXZ_F_DEDUP  4

/* header field offsets */
#define H_OFF_MAGIC        0
#define H_OFF_VERSION      4
#define H_OFF_FLAGS        6
#define H_OFF_MAN_CSIZE    8
#define H_OFF_MAN_RSIZE    16
#define H_OFF_MAN_XXH      24
#define H_OFF_MAN_METHOD   32
#define H_OFF_HEADERSIZE   36
#define H_OFF_SOLID_CSIZE  40
#define H_OFF_SOLID_RSIZE  48
#define H_OFF_SOLID_XXH    56
#define H_OFF_SOLID_METHOD 64
#define H_OFF_SOLID_PROPS  65
#define H_OFF_STORED_SIZE  76
#define H_OFF_STORED_XXH   84
#define H_OFF_TOTAL_INPUT  92
#define H_OFF_FILE_COUNT   100
#define H_OFF_UNIQUE_COUNT 104
#define H_OFF_HEADER_XXH   108

/* progress phases */
#define NXZ_P_SCAN     1
#define NXZ_P_HASH     2
#define NXZ_P_ANALYZE  3
#define NXZ_P_COMPRESS 4
#define NXZ_P_FINALIZE 5
#define NXZ_P_EXTRACT  6
#define NXZ_P_VERIFY   7
#define NXZ_P_DUPS     8

/* return codes */
#define NXZ_R_OK       0
#define NXZ_R_CANCELED 1
#define NXZ_R_CORRUPT  2
#define NXZ_R_IO       3
#define NXZ_R_ARGS     4
#define NXZ_R_MEMORY   5
#define NXZ_R_BIG      6     /* entry too large for requested buffer read */

/* method modes */
#define NXZ_MODE_AUTO  0
#define NXZ_MODE_SPEED 1
#define NXZ_MODE_BEST  2
#define NXZ_MODE_STORE 3

/* ---- progress callback: return 1 to cancel ---- */
typedef int (*nxz_progress_fn)(void *ctx, int phase, u64 done, u64 total, const char *note);

/* ---- entry list ---- */
typedef struct nxz_entry {
    char *rel;          /* '/'-separated utf8 relative path (no leading slash) */
    char *abs;          /* platform absolute path (create phase only; NULL on read) */
    u8    is_dir;
    u64   size;
    s64   mtime;        /* unix seconds */
    u8    kind;         /* 0=solid, 1=stored (unique files only) */
    u64   data_pos;     /* offset inside solid raw stream or stored section */
    int   dup_of;       /* index of unique entry with same content, -1 = none */
    u8    sha[32];      /* sha-256 of raw content (zeros for dirs/empty) */
} nxz_entry;

typedef struct nxz_list {
    nxz_entry *e;
    int n, cap;
} nxz_list;

/* ---- statistics ---- */
typedef struct nxz_stats {
    u64    raw_total;      /* sum of all input file bytes (incl duplicates) */
    u64    dedup_saved;
    u64    arc_size;
    int    files, dirs, dups, skipped, failed;
    int    method_used;    /* NXZ_M_* */
    int    canceled;
    int    code;           /* NXZ_R_* */
    double elapsed;
} nxz_stats;

/* ---- growable buffer ---- */
typedef struct nxz_buf { u8 *p; size_t n, cap; } nxz_buf;
void   nxz_buf_init(nxz_buf *b);
void   nxz_buf_put(nxz_buf *b, const void *data, size_t n);
void   nxz_buf_free(nxz_buf *b);

/* ================= portability layer (nxz_port.c) ================= */
FILE *nxz_fopen(const char *path, const char *mode);
int   nxz_fsize(const char *path, u64 *size, int *is_dir, s64 *mtime);   /* 0=ok */
int   nxz_mkdir_one(const char *path);       /* 0 = exists or created */
int   nxz_walk_dir(const char *abs, const char *rel, nxz_list *out, const char *skip_abs);
int   nxz_list_add(nxz_list *L, const char *rel, const char *abs, int is_dir, u64 size, s64 mtime);
void  nxz_list_free(nxz_list *L);
void  nxz_list_sort(nxz_list *L);
int   nxz_list_index_of(nxz_list *L, const char *rel);

char *nxz_norm_path(const char *p);          /* '\\'->'/', strip "./", trailing '/' (malloc) */
char *nxz_basename(const char *p);           /* malloc'd final component */
char *nxz_dirname(const char *p);            /* malloc'd parent ("" if none) */
char *nxz_abspath(const char *p);            /* canonical absolute path (malloc) */
int   nxz_mkdirs(const char *path_utf8);     /* recursive; 0=ok */
void  nxz_set_mtime(const char *path, s64 unix_sec);
int   nxz_is_sep(char c);
int   nxz_safe_relpath(const char *rel);     /* 1 = safe to extract */

/* wide-aware argv (utf8); caller must nxz_free_args */
char **nxz_get_args(int *argc);
void   nxz_free_args(char **argv);

#ifdef _WIN32
wchar_t *nxz_utf8_to_utf16(const char *s, int *out_len);
char    *nxz_utf16_to_utf8(const wchar_t *w, int *out_len);
#endif

void  nxz_console_init(void);                /* Windows: attach parent console + UTF-8 */

/* LE serialization helpers */
static inline u64 rd_u64(const u8 *p){ u64 v; memcpy(&v,p,8); return v; }
static inline u32 rd_u32(const u8 *p){ u32 v; memcpy(&v,p,4); return v; }
static inline u16 rd_u16(const u8 *p){ u16 v; memcpy(&v,p,2); return v; }
static inline void wr_u64(u8 *p, u64 v){ memcpy(p,&v,8); }
static inline void wr_u32(u8 *p, u32 v){ memcpy(p,&v,4); }
static inline void wr_u16(u8 *p, u16 v){ memcpy(p,&v,2); }

/* misc */
char *nxz_human(u64 bytes);                  /* "12.4 MB" (malloc) */
s64   nxz_now_msec(void);

/* ================= hashing (nxz_hash.c) ================= */
typedef struct { u32 s[8]; u64 len; u8 buf[64]; size_t blen; } nxz_sha256;
void nxz_sha256_init(nxz_sha256 *c);
void nxz_sha256_update(nxz_sha256 *c, const void *data, size_t n);
void nxz_sha256_final(nxz_sha256 *c, u8 out[32]);
void nxz_sha256_buf(const void *data, size_t n, u8 out[32]);

/* XXH64 wrapper (zstd's bundled xxhash, namespaced) */
void *nxz_xxh_create(void);                  /* XXH64_state_t* */
void  nxz_xxh_free(void *st);
void  nxz_xxh_reset(void *st);
void  nxz_xxh_update(void *st, const void *d, size_t n);
u64   nxz_xxh_digest(void *st);
u64   nxz_xxh_buf(const void *d, size_t n);

/* ================= engines (nxz_eng.c) ================= */
/* read callback: returns bytes read (0 = EOF), (size_t)-1 on error */
typedef size_t (*nxz_read_fn)(void *ctx, u8 *buf, size_t n);

/* stream compress from reader into FILE*.
   level: zstd level or lzma level; workers: zstd nbWorkers (ignored for lzma);
   dict: lzma dict size in bytes (0 = default);
   lzprops_out: filled with 5-byte LZMA props when method==LZMA (must be non-NULL then) */
int nxz_compress_stream(nxz_read_fn rd, void *rdctx, FILE *out,
                        int method, int level, int workers, u64 dict,
                        u64 raw_total_hint,
                        void *xxh_raw, void *xxh_comp,
                        u64 *raw_out, u64 *comp_out,
                        nxz_progress_fn cb, void *cbctx, int phase,
                        u8 *lzprops_out);

/* stream decompress from FILE* (at current pos, comp_size bytes) into sink */
int nxz_decompress_stream(FILE *in, u64 comp_size, u64 raw_size, int method,
                          const u8 *lzprops, int (*sink)(void*, const u8*, size_t), void *sinkctx,
                          nxz_progress_fn cb, void *cbctx, int phase,
                          void *xxh_raw /* optional */);

/* buffer variants (malloc'd output; return comp size or (size_t)-1) */
size_t nxz_zstd_compress_buf(const u8 *in, size_t n, u8 **out, int level, int workers, int wlog);
size_t nxz_lzma_compress_buf(const u8 *in, size_t n, u8 **out, int level, u64 dict, u8 props[5]);
/* buffer decompress: exact-size output buffer; 0=ok */
int nxz_zstd_decompress_buf(const u8 *in, size_t cn, u8 *out, size_t outn);
int nxz_lzma_decompress_buf(const u8 *in, size_t cn, u8 *out, size_t outn, const u8 props[5]);

/* ================= format (nxz_fmt.c) ================= */
int nxz_create_archive(const char *archive, const char **roots, int nroots,
                       int mode, int workers, int dedup,
                       nxz_progress_fn cb, void *cbctx, nxz_stats *st);
int nxz_extract_archive(const char *archive, const char *outdir, int overwrite,
                        nxz_progress_fn cb, void *cbctx, nxz_stats *st);
int nxz_test_archive(const char *archive, nxz_progress_fn cb, void *cbctx, nxz_stats *st);
int nxz_list_archive(const char *archive, nxz_stats *st);

/* ---- random access: browse/preview/selective extract (nxz_fmt.c) ---- */
typedef struct nxz_arc nxz_arc;

/* open archive + load manifest into L (caller nxz_list_free). NULL on error. */
nxz_arc *nxz_arc_open(const char *archive, nxz_list *L, nxz_stats *st);
void     nxz_arc_close(nxz_arc *a);

/* read one entry's raw content into out (caller nxz_buf_free).
   dup entries resolved to their unique source. returns NXZ_R_BIG if size>max_read. */
int nxz_read_entry(nxz_arc *a, const nxz_list *L, int idx, nxz_buf *out, u64 max_read,
                   nxz_progress_fn cb, void *cbctx);

/* extract selected entries (indices) into outdir. dir indices pull their subtree.
   single pass over the solid stream; SHA-256 verified per file. */
int nxz_extract_selected(nxz_arc *a, const nxz_list *L, const int *idxs, int nidx,
                         const char *outdir, int overwrite,
                         nxz_progress_fn cb, void *cbctx, nxz_stats *st);

/* ================= GUI (nxz_gui.c, Windows only) ================= */
#ifdef _WIN32
int nxz_gui_main(const char *prefill);  /* NULL = empty GUI, else prefill source path */
#endif

#endif /* NXZ_H */
