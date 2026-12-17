/* ============================================================
 * NexZip — SHA-256 + XXH64 wrappers
 * ============================================================ */
#include "nxz.h"
#include "xxhash.h"

/* ---------------- SHA-256 ---------------- */
static const u32 K256[64] = {
0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2 };

#define ROR(x,n) (((x)>>(n)) | ((x)<<(32-(n))))

static void sha256_block(nxz_sha256 *c, const u8 *p){
    u32 w[64];
    for(int i=0;i<16;i++)
        w[i] = ((u32)p[i*4]<<24)|((u32)p[i*4+1]<<16)|((u32)p[i*4+2]<<8)|((u32)p[i*4+3]);
    for(int i=16;i<64;i++){
        u32 s0 = ROR(w[i-15],7) ^ ROR(w[i-15],18) ^ (w[i-15]>>3);
        u32 s1 = ROR(w[i-2],17) ^ ROR(w[i-2],19) ^ (w[i-2]>>10);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    u32 a=c->s[0],b=c->s[1],cc=c->s[2],d=c->s[3],e=c->s[4],f=c->s[5],g=c->s[6],h=c->s[7];
    for(int i=0;i<64;i++){
        u32 S1 = ROR(e,6)^ROR(e,11)^ROR(e,25);
        u32 ch = (e&f)^((~e)&g);
        u32 t1 = h+S1+ch+K256[i]+w[i];
        u32 S0 = ROR(a,2)^ROR(a,13)^ROR(a,22);
        u32 maj = (a&b)^(a&cc)^(b&cc);
        u32 t2 = S0+maj;
        h=g; g=f; f=e; e=d+t1; d=cc; cc=b; b=a; a=t1+t2;
    }
    c->s[0]+=a; c->s[1]+=b; c->s[2]+=cc; c->s[3]+=d;
    c->s[4]+=e; c->s[5]+=f; c->s[6]+=g; c->s[7]+=h;
}

void nxz_sha256_init(nxz_sha256 *c){
    c->s[0]=0x6a09e667; c->s[1]=0xbb67ae85; c->s[2]=0x3c6ef372; c->s[3]=0xa54ff53a;
    c->s[4]=0x510e527f; c->s[5]=0x9b05688c; c->s[6]=0x1f83d9ab; c->s[7]=0x5be0cd19;
    c->len=0; c->blen=0;
}

void nxz_sha256_update(nxz_sha256 *c, const void *data, size_t n){
    const u8 *p=(const u8*)data;
    c->len += n;
    if(c->blen){
        size_t take = 64-c->blen; if(take>n) take=n;
        memcpy(c->buf+c->blen, p, take);
        c->blen += take; p+=take; n-=take;
        if(c->blen==64){ sha256_block(c,c->buf); c->blen=0; }
    }
    while(n>=64){ sha256_block(c,p); p+=64; n-=64; }
    if(n){ memcpy(c->buf,p,n); c->blen=n; }
}

void nxz_sha256_final(nxz_sha256 *c, u8 out[32]){
    u64 bits = c->len*8;
    u8 pad = 0x80;
    nxz_sha256_update(c,&pad,1);
    u8 z=0;
    while(c->blen!=56) nxz_sha256_update(c,&z,1);
    u8 lenb[8];
    for(int i=0;i<8;i++) lenb[i]=(u8)(bits>>(56-8*i));
    /* len bytes must not be counted again; save/restore */
    u64 saved = c->len;
    nxz_sha256_update(c,lenb,8);
    c->len = saved;
    for(int i=0;i<8;i++){
        out[i*4]  =(u8)(c->s[i]>>24); out[i*4+1]=(u8)(c->s[i]>>16);
        out[i*4+2]=(u8)(c->s[i]>>8);  out[i*4+3]=(u8)(c->s[i]);
    }
}

void nxz_sha256_buf(const void *data, size_t n, u8 out[32]){
    nxz_sha256 c; nxz_sha256_init(&c);
    nxz_sha256_update(&c,data,n);
    nxz_sha256_final(&c,out);
}

/* ---------------- XXH64 ---------------- */
void *nxz_xxh_create(void){ return (void*)XXH64_createState(); }
void  nxz_xxh_free(void *st){ XXH64_freeState((XXH64_state_t*)st); }
void  nxz_xxh_reset(void *st){ XXH64_reset((XXH64_state_t*)st, 0); }
void  nxz_xxh_update(void *st, const void *d, size_t n){ XXH64_update((XXH64_state_t*)st, d, n); }
u64   nxz_xxh_digest(void *st){ return XXH64_digest((XXH64_state_t*)st); }
u64   nxz_xxh_buf(const void *d, size_t n){ return XXH64(d, n, 0); }
