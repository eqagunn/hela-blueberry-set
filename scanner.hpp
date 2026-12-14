// Fixed-width bytes with masked displacement fields. First eleven patterns
// are unique search roots. The remaining helpers are reached by reference.
typedef struct {
    const u8 *bytes,*check;
    const char *name;
    u32 size,anchor,hits;
    u8 *found;
} Pattern;
#include "build/generated.h"

typedef struct {u8 *start;u32 size;} Code;
static int inside(Code code,u8 *a,u32 size){
    return size<=code.size && (u64)a-(u64)code.start<=code.size-size;
}
static Code codeSection(u8 *base){
    Code none={0,0};
    if(!base || *(u16*)base!=0x5a4d)return none;
    u32 off=*(u32*)(base+60);
    if(off<64||off>4096)return none;
    u8 *pe=base+off;
    if(*(u32*)pe!=0x4550||*(u16*)(pe+4)!=0x8664||*(u16*)(pe+24)!=0x20b)return none;
    u32 count=*(u16*)(pe+6),image=*(u32*)(pe+80);
    u8 *section=pe+24+*(u16*)(pe+20);
    if(count>96||section+40*count>base+*(u32*)(pe+84))return none;
    for(u32 i=0;i<count;i++,section+=40){
        if(*(u32*)section!=0x7865742e || *(u32*)(section+4)!=0x74)continue;
        u32 size=*(u32*)(section+8),rva=*(u32*)(section+12);
        if(!size||rva>=image||size>image-rva||!(*(u32*)(section+36)&0x20000000))return none;
        return Code{base+rva,size};
    }
    return none;
}
static int matches(Pattern *p,u8 *a){
    for(u32 i=0;i<p->size;i++)if(p->check[i] && a[i]!=p->bytes[i])return 0;
    return 1;
}
static u32 pairKey(const u8 *a){return (a[0]*37u+a[1])&1023u;}
// Shared skip table. Collisions only shorten a skip. The full masked pattern
// must match, even after a hit on its eight-byte anchor.
static void scan(Code code,Pattern *p){
    u8 shift[1024];
    for(u32 i=0;i<sizeof shift;i++)shift[i]=7;
    for(int i=0;i<Quest;i++){
        const u8 *anchor=p[i].bytes+p[i].anchor;
        for(int j=0;j<7;j++){
            u32 key=pairKey(anchor+j);
            if(shift[key]>6-j)shift[key]=6-j;
        }
    }
    if(code.size<8)return;
    for(u32 pos=0;pos<=code.size-8;){
        u8 *a=code.start+pos;
        u32 delta=shift[pairKey(a+6)];
        if(delta){pos+=delta;continue;}
        for(int i=0;i<Quest;i++){
            Pattern *q=p+i;
            if(q->hits>=2||pos<q->anchor||*(const u64*)a!=*(const u64*)(q->bytes+q->anchor))continue;
            u8 *candidate=a-q->anchor;
            if(inside(code,candidate,q->size)&&matches(q,candidate)){
                q->hits++;q->found=candidate;
            }
        }
        pos++;
    }
}
static u8 *relative(u8 *next){return next+*(int*)(next-4);}
