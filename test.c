#include <stdio.h>
#include <sys/mman.h>
#include <string.h>
#include <assert.h>
#define M __attribute__((ms_abi))
char *game;
M void* base(){return game;}
M int yes(){return 1;}
M int name(void*x,void*y){memcpy(y,u"C:\\test.asi",24);return 11;}
#include <stdlib.h>
#include <stdint.h>
int mask,logs,iniWrites,failAt,attempts,flushFail,flushes,numeric;
M long createFile(void*p,int access,int share,void*sa,int creation){
 if(creation==1){
  assert(access==0x40000000 && !memcmp(p,u"C:\\HelaBlueberrySet.ini",sizeof(u"C:\\HelaBlueberrySet.ini")));
  return mask==-1 && !iniWrites ? 2 : -1;
 }
 assert(!memcmp(p,u"C:\\HelaBlueberrySet.log",sizeof(u"C:\\HelaBlueberrySet.log")));
 assert(creation==(logs?4:2));return 1;
}
M int msg(void*x,char*y,int n,int*w){
 if(x==(void*)2){
  FILE*f=fopen("HelaBlueberrySet.ini","rb");assert(f);char buf[4096];
  assert(n>0 && n<4096 && fread(buf,1,4096,f)==(unsigned)n && !memcmp(y,buf,n));fclose(f);
  iniWrites++;*w=n;return 1;
 }
 logs++;*w=n;fwrite(y,1,n,stdout);return 1;}
M void clockStub(unsigned short*t){unsigned short v[]={2026,12,1,14,22,10,9,0};memcpy(t,v,sizeof v);}
M int protect(void*x,int n,int flag,int*old){*old=32;return !(flag==64 && ++attempts==failAt);}
M int flush(void){return ++flushes!=flushFail;}
M long query(const void*p,void*r,long n){
 memset(r,0,n);*(long*)r=(long)p;*(long*)(r+24)=8192;*(int*)(r+32)=4096;*(int*)(r+36)=4;return n;
}
M int ini(unsigned short*sec,unsigned short*k,unsigned short*d,unsigned short*out,int len,unsigned short*path){
 assert(len==16);
 assert(*sec!='N');
 assert(!memcmp(path,u"C:\\HelaBlueberrySet.ini",sizeof(u"C:\\HelaBlueberrySet.ini")));
 int id=*k=='L'?2:k[1]=='i'?1:0;
 char*key=((char*[]){"HaveBlueberrySet","HideGetRewardsButton","LogFile"})[id];
 while(*key)assert(*key++==*k++);
 assert(!*k && *sec==(id==2?'M':'P') && *d==(id?'f':'t'));
 if(numeric==2+id){memcpy(out,u"fals",10);return 4;}
 if(mask<0){int i=0;while(d[i]){out[i]=d[i];i++;}out[i]=0;return i;}
 int bit=mask&(1<<id);
 if(numeric==1){*out=bit?'1':'0';out[1]=0;return 1;}
 memcpy(out,bit?u"TrUe":u"FaLsE",bit?10:12);return bit?4:5;
}
char profile[512];
void redirect(char*p,void*t){memcpy(p,"\x48\xb8",2);memcpy(p+2,&t,8);memcpy(p+10,"\xff\xe0",2);}
#define U32(a) (*(uint32_t*)(a))
#define U16(a) (*(uint16_t*)(a))
static char *load(char **state,int *entry){
 FILE*f=fopen("HelaBlueberrySet.asi","rb");assert(f);
 char buf[1024];assert(fread(buf,1,1024,f)==1024);
 char *pe=buf+U32(buf+60);*entry=U32(pe+40);
 char*m=mmap(0,U32(pe+80),7,34,-1,0);assert(m!=MAP_FAILED);
 for(int i=0;i<U16(pe+6);i++){
  char *sec=pe+24+U16(pe+20)+40*i;
  fseek(f,U32(sec+20),0);assert(fread(m+U32(sec+12),1,U32(sec+16),f)==U32(sec+16));
 }
 fclose(f);
 char *rel=m+U32(pe+176);assert(U32(rel+4)==12);
 char **slot=(void*)(m+U32(rel)+(U16(rel+8)&4095));
 *state=*slot=m+((uintptr_t)*slot-*(uintptr_t*)(pe+48));
 void*api[]={yes,createFile,flush,clockStub,name,base,ini,protect,query,msg};
 assert(U32(pe+236)==sizeof api+8);memcpy(m+U32(pe+232),api,sizeof api);
 return m;
}
int saves;
M void persist(void*p){assert(p==profile);saves++;}
void *table[100]={[87]=persist};
const unsigned short*names[]={u"PlayerCustomizationDataAsset",u"PCA_FurPattern_White",u"PCA_FurPattern_BigSpots1",u"PCA_FurPattern_Concrete",u"PCA_FurPattern_Dipped",u"PCA_FurPattern_Default",u"PCA_FurPattern_FTBBellyFace",u"PCA_YellowBackpack",u"PCA_OrangeBackpack",u"PCA_BlackBackpack",u"PCA_BlueBackpack",u"PCA_GrayBackpack",u"PCA_GreenBackpack",u"PCA_PinkBackpack",u"PCA_PurpleBackpack",u"PCA_RedBackpack",u"PCA_WhiteBackpack",u"PCA_Hat_PinCushion",u"PCA_Hat_Antler",u"PCA_Hat_ThreadSpool",u"PCA_Hat_RedYarn",u"PCA_Neck_BigButton",u"PCA_Neck_YarnBracelet",u"PCA_Neck_Buttons",u"PCA_Necklace_BowNecklace",u"PCA_Hat_Bluebell",u"PCA_FurPattern_Bullfinch",u"PCA_FurPattern_CuckooWrasse",u"PCA_Neck_PikeTooth",u"PCA_FurPattern_Mallard",u"PCA_Neck_MetalRings",u"PCA_FurPattern_Fox",u"PCA_FurPattern_BeeBeetle",u"PCA_FurPattern_GreatBird",u"PCA_Hat_CarDice",u"PCA_Hat_PineCone",u"PCA_Hat_GramophoneFunnel",u"PCA_Hat_SockMask",u"PCA_FurPattern_Burbot",u"PCA_Neck_MesuringTape",u"PCA_Hat_WitchLeaf",u"PCA_FurPattern_Magpie",u"PCA_FurPattern_Woodpecker",u"PCA_FurPattern_Curlew",u"PCA_Hat_CitrusMowhawk",u"PCA_Hat_PaperCup",u"PCA_Neck_CandyRing",u"PCA_Hat_Crayon",u"PCA_Hat_TeaCup",u"PCA_Neck_Macaroni",u"PCA_Hat_Cog",u"PCA_Hat_AcornBaret_01",u"PCA_Hat_ChessPiece",u"PCA_FurPattern_Toxic",u"PCA_Neck_Bandana",u"PCA_FurPattern_Patchy",u"PCA_Hat_SeaShell",u"PCA_Neck_FlowerMane",u"PCA_Hat_HoseClamp",u"PCA_FurPattern_Badger",u"PCA_Hat_EggShell",u"PCA_Hat_Thimble",u"PCA_Hat_BottleCapCrown",u"PCA_Neck_HairTie",u"PCA_FurPattern_Goose",u"PCA_Hat_Cork",u"PCA_FurPattern_Salmon",u"PCA_Hat_SpringCrown",u"PCA_FurPattern_Siamese",u"PCA_Neck_CanCap",u"PCA_FurPattern_Perch",u"PCA_FurPattern_BlueBird",u"PCA__FurPattern_Tux",u"PCA_Neck_HoseRing",u"PCA_FurPattern_Palomino",u"PCA_Hat_FishLure",u"PCA_Hat_CandyRing",u"PCA_FurPattern_dalmatian",u"PCA_Hat_WitchTwig",u"PCA_Hat_MusicBox",u"PCA_Hat_Butterfly",u"PCA_Neck_Ring",u"PCA_Hat_BlueBerryWreath",u"PCA_FurPattern_Blueberry",u"PCA_Neck_BlueBerryNeck",u"PCA_BlueberryBackpack"};
M void make(long*out,unsigned short*name,int mode){
 if(name[0]=='D'){static const unsigned short target[]=u"DataLayer_022C618B4CB01C500B8E609E97B3ADAE";assert(!memcmp(name,target,sizeof(target)));*out=777;return;}
 if(!memcmp(name,u"BTN_Subscribe",sizeof(u"BTN_Subscribe"))){*out=333;return;}
 if(!memcmp(name,u"W_Menu_Buttons_C",sizeof(u"W_Menu_Buttons_C"))){*out=222;return;}
 assert(mode==1);for(int i=0;i<86;i++){
 int j=0;while(names[i][j]==name[j] && name[j])j++;
 if(!name[j]&&!names[i][j]){*out=5001+i;return;}}
 assert(0);
}
long items[100][2];
#include <stdlib.h>
typedef struct {long type,id;} Id;
typedef struct {Id *data;int count,cap;} Arr;
int grows,shows,eligible,success;
M int add(Arr*a,Id*i){
 for(int j=0;j<a->count;j++)if(!memcmp(&a->data[j],i,16))return j;
 if(a->count==a->cap){grows++;a->cap+=8;a->data=realloc(a->data,16*a->cap);}
 a->data[a->count]=*i;return a->count++;
}
M int popup(void*p){shows++;return success;}
M void view(char*o,Arr*dest){*dest=*(Arr*)(o+216);}
void setup(Arr*a,int n){a->cap=a->count=n;a->data=calloc(n,16);
for(int i=0;i<n;i++)a->data[i]=(Id){5001,5002+i};}
void verify(Arr*a,int n){assert(a->count==n);for(int i=0;i<n;i++)assert(a->data[i].type==5001 && a->data[i].id==5002+i);}
void page(int rva){assert(!mprotect(game+(rva&~4095),4096,7));}

int regrants;
M void autoGrant(void *component){regrants++;}
int calls,lastVisibility;
M void setVisibility(void*obj,unsigned char vis){calls++;lastVisibility=vis;}
int main(int argc,char**argv){
*(void***)profile=table;

game=mmap(0,0xc6f2000,3,34,-1,0);
FILE*f=fopen(getenv("HELA_EXE")?getenv("HELA_EXE"):"../in/Hela-Win64-Shipping.exe","rb");assert(f);
fread(game,1,0x600,f);fread(game+4096,1,0x8d9f8fc,f);
char *state;int entryRva;char*m=load(&state,&entryRva);
M int (*run)(void*,int,void*)=(void*)(m+entryRva);
int addr[]={0x60bd7b6,0x60c51ca,0x60ca797,0x60bb00b,0x60a9b90,0x608b507,0x4fdc859,0x3830130,0x60bb2f9};
char old[9][14];
for(int j=0;j<9;j++)memcpy(old[j],game+addr[j],14);
#define START do{memset(state,0,6400);logs=attempts=flushes=0;assert(run(m,1,0)==1);}while(0)
#define RESTORE for(int j=0;j<9;j++)memcpy(game+addr[j],old[j],14)
#define HOOK(j) ((unsigned char)game[addr[j]]==255)
if(getenv("ISOLATED")){
 // Actual one-mode startup. Only exercise sites installed in that mode.
 mask=atoi(getenv("ISOLATED"));numeric=0;START;
 int on=mask<0||mask&1;
 char *prefix="\x55\x53\x56\x57\x41\x55\x41\x56\x48\x83\xec\x68\x49\x89\xcd\x49\x89\xd6\x4c\x89\xc7\x4c\x89\xc5\x4c\x89\xc8\x31\xf6";
 char *suffix="\x48\x83\xc4\x68\x41\x5e\x41\x5d\x5f\x5e\x5b\x5d\xc3";
 page(0x60ca797);page(0x149abf0);page(0x1519c90);
 redirect(game+0x149abf0,make);redirect(game+0x1519c90,add);
 typedef int M Fn(void*,void*,void*,void*);
 Fn *sync=(void*)(game+0x60ca797-strlen(prefix));
 memcpy(sync,prefix,strlen(prefix));memcpy(game+0x60ca7a6,suffix,strlen(suffix));
 Arr *a=(Arr*)(profile+216);setup(a,on?81:85);
 char ctl[4096]={0};profile[208]=1;
 for(int k=0;k<3;k++){
   assert(sync(profile,profile,ctl,profile)==on);verify(a,on?85:81);
   assert(saves==1 && state[10]==on && profile[208]==1);
 }
 puts("PASS isolated");return 0;
}
for(numeric=0;numeric<2;numeric++)for(mask=-1;mask<8;mask++){
 START;int on=mask<0||mask&1, menu=mask>=0&&!!(mask&2);
 assert(!!logs==(mask>=0&&!!(mask&4)));
 assert(HOOK(0)&&HOOK(2)&&HOOK(3)&&HOOK(8)==on&&HOOK(1)==!on&&HOOK(4)==!on&&HOOK(5)==!on);
 assert(HOOK(6)==menu&&HOOK(7)==menu&&game[0x624f6fe]==(char)0xe8);
 RESTORE;
}
assert(iniWrites==1);
mask=7;numeric=0;
char *relocated=game+0x2000000;char displaced[64];memcpy(displaced,relocated,64);
memcpy(relocated,game+addr[2],38);
START;assert(!HOOK(2)&&HOOK(6));RESTORE;
game[addr[2]]^=1;
START;assert((unsigned char)*relocated==255 && !HOOK(2) && HOOK(6));
assert(*(char**)(state+120)==relocated);
RESTORE;memcpy(relocated,displaced,64);
game[addr[8]+29]^=1;START;assert(!HOOK(2)&&HOOK(6));RESTORE;game[addr[8]+29]^=1;
puts("PASS: relocated site, duplicate signature, invalid call target and exact create-only INI");
mask=6;numeric=2;START;assert(!HOOK(0)&&HOOK(6));RESTORE;
numeric=3;START;assert(HOOK(0)&&!HOOK(6));RESTORE;
numeric=0;
for(int j=0;j<8;j++){
 game[addr[j]]^=1;START;assert(HOOK(0)==(j>=6)&&HOOK(6)==(j<6));RESTORE;
}
for(int f=1;f<=8;f++)for(int k=0;k<2;k++){
 failAt=k?f:0;flushFail=k?0:f;START;
 for(int j=0;j<8;j++)if((j<6)==(f<=6))assert(!memcmp(game+addr[j],old[j],14));else assert(HOOK(j));
 RESTORE;
}
failAt=flushFail=0;puts("PASS: missing INI defaults, all settings, invalid options, conflicts and rollback");
mask=7;START;char targets[152];memcpy(targets,state+104,152);char notice[14];memcpy(notice,game+addr[8],14);RESTORE;
mask=6;START;for(int z=0;z<19;z++)if(!((long*)(state+104))[z])memcpy(state+104+8*z,targets+8*z,8);memcpy(game+addr[8],notice,14);
// Now exercise both mode-specific adapters in the same simulated game.
int offsets[]={0x60ca797,0x60bd7b6,0x60c51ca,0x60bb2f9};
int end[]={0x60ca7a6,0x60bd7c8,0x60c51dc,0x60bb370,0x60bb332};
char pre[]="\x55\x53\x56\x57\x41\x55\x41\x56\x48\x83\xec\x68\x49\x89\xcd\x49\x89\xd6\x4c\x89\xc7\x4c\x89\xc5\x4c\x89\xc8\x31\xf6";
char post[]="\x48\x83\xc4\x68\x41\x5e\x41\x5d\x5f\x5e\x5b\x5d\xc3";
typedef int M callback(void*,void*,void*,void*); callback *fn[4];
for(int i=0;i<4;i++){page(offsets[i]);fn[i]=(void*)(game+offsets[i]-sizeof(pre)+1);memcpy(fn[i],pre,sizeof(pre)-1);}
for(int i=0;i<5;i++)memcpy(game+end[i],post,sizeof(post)-1);
page(0x149abf0);redirect(game+0x149abf0,make);
page(0x4fdc859);page(0x3830130);page(0x1317dc0);
game[0x1317dc0]=0xc3;
char *entry=game+0x4fdc859;
char prefix[]="\x53\x48\x83\xec\x20\x48\x89\xcb";
memcpy(entry-sizeof(prefix)+1,prefix,sizeof(prefix)-1);
game[0x4fdc873]=0xc3;
M void (*activate)(void*)=(void*)(entry-sizeof(prefix)+1);
long widget[200]={0},cls[12]={0},prop[12]={0},button[8]={0},otherButton[8]={0},vtable[100]={0};
widget[2]=(long)cls;cls[3]=222;cls[10]=(long)prop;prop[4]=333;prop[6]=1L+(8L<<32);prop[8]=0x500L<<32;
widget[160]=(long)button;button[3]=otherButton[3]=333;button[0]=otherButton[0]=(long)vtable;vtable[88]=(long)setVisibility;
cls[3]=111;activate(widget);assert(!calls);cls[3]=222;
activate(widget);assert(calls==1 && lastVisibility==1);
char *v=game+0x3830130;
char vp[]="\x48\x89\x5c\x24\x10\x57\x48\x83\xec\x20\x48\x89\xd3\x48\x89\xcf\x44\x88\x44\x24\x30";
memcpy(v-sizeof(vp)+1,vp,sizeof(vp)-1);
M void (*change)(void*,void*,int)=(void*)(v-sizeof(vp)+1);
long frame[8]={0};frame[4]=123;
change(button,frame,0);assert(frame[4]==124 && lastVisibility==1);
change(otherButton,frame,0);assert(frame[4]==125 && !lastVisibility);
button[3]=444;frame[4]=0;change(button,frame,3);assert(!frame[4] && lastVisibility==3);
activate(widget);assert(calls==4);
page(0x60a9b90);page(0x608b507);page(0x443f9f0);page(0x3d9d180);
redirect(game+0x443f9f0,yes);redirect(game+0x3d9d180,yes);
char prefix4[]="\x41\x57\x41\x56\x48\x81\xec\x48\x01\x00\x00\x49\x89\xcf\x49\x89\xce";
char suffix4[]="\x48\x89\xc8\x48\x81\xc4\x48\x01\x00\x00\x41\x5e\x41\x5f\xc3";
int addrs[]={0x60a9b90,0x608b507};
typedef long M layerfunc(void*);layerfunc *filter[2];
for(int j=0;j<2;j++){
 char*entry4=game+addrs[j]-sizeof(prefix4)+1;
 memcpy(entry4,prefix4,sizeof(prefix4)-1);filter[j]=(void*)entry4;
 memcpy(game+addrs[j]+15+j,suffix4,sizeof(suffix4)-1);
}
struct World { char padding[0x488];long *data;int count,cap; long loaded[4]; } world={0};
long data[512]={11,777,22,777,33,0x100000309L};
world.data=data;world.count=6;world.cap=512;world.loaded[0]=777;
assert(filter[0](&world)==4 && data[0]==11 && data[1]==22 && data[2]==33 && data[3]==0x100000309L);
assert(filter[0](&world)==4 && world.cap==512 && world.loaded[0]==777);
world.count=0;assert(filter[0](&world)==0);
world.count=513;filter[1](&world);assert(world.count==513);
if(argc>1){
 FILE*lists=fopen(argv[1],"rb"); assert(lists);
 for(int i=0;i<3;i++){
  int n;assert(fread(&n,4,1,lists)==1 && n==138+(i!=0));
  long ids[512];assert(fread(ids,8,n,lists)==n);
  for(int j=0;j<2;j++){
   memcpy(data,ids,8*n);world.count=n;filter[j](&world);assert(world.count==138);
   int pos=0;for(int k=0;k<n;k++)if(ids[k]!=777)assert(data[pos++]==ids[k]);
   assert(pos==138 && world.loaded[0]==777 && world.cap==512);
   filter[j](&world);assert(world.count==138);
  }
 }
 fclose(lists);puts("All three world layer lists passed both paths.");
}
state[8]=1;
page(0x1519c90);redirect(game+0x1519c90,add);
page(0x5fa2e00);redirect(game+0x5fa2e00,view);
page(0x62014c0);redirect(game+0x62014c0,popup);
char questTail[]="\xb0\x00\x48\x8b\x5c\x24\x60\x48\x83\xc4\x40\x5f\x5e\x5d\xc3";
page(0x60bc649);memcpy(game+0x60bc649,questTail,sizeof(questTail)-1);
char ctl[4096]={0},comp[512]={0};
Arr *a=(Arr*)(profile+216),*pending=(Arr*)(ctl+0x970),*live=(Arr*)(comp+216);
#define SYNC fn[0](profile,profile,ctl,profile)
#define MERGE fn[1](profile,profile,ctl,profile)
#define VIEW fn[2](profile,ctl,ctl,comp)
#define POP fn[3](profile,profile,ctl,profile)
// Exercise the actual conditional call with a mock grant target.
page(0x60b8144);page(0x5fa3670);redirect(game+0x5fa3670,autoGrant);
char enter[]="\x41\x57\x56\x57\x48\x83\xec\x20\x49\x89\xcf\x48\x89\xd6\x31\xff";
char leave[]="\x48\x83\xc4\x20\x5f\x5e\x41\x5f\xc3";
char *gate=game+0x60b8144-sizeof(enter)+1;
memcpy(gate,enter,sizeof(enter)-1);memcpy(game+0x60b8152,leave,sizeof(leave)-1);
M void (*checkGrant)(char*,char*)=(void*)gate;
char packet[64]={0};
packet[48]=1;checkGrant(packet,comp);assert(regrants==1);
// Exercise both timer-registration exits and an interrupted notification.
page(0x60bb00b);
char *gateStart=game+0x60bb00b;
memcpy(gateStart-3,"\x48\x89\xc8",3);
memcpy(game+0x60bb01c,"\xb8\x01\x00\x00\x00\xc3",6);
memcpy(game+0x60bb243,"\x31\xc0\xc3",3);
typedef int M Gate(void*);
Gate *schedule=(void*)(gateStart-3);
state[8]=0;assert(!schedule(profile));
state[8]=1;profile[209]=1;assert(schedule(profile));
setup(a,81);saves=shows=0;SYNC;assert(state[10] && schedule(profile));
game[0x60bc64a]=0;POP;assert(!shows && state[10]);
// Session ends before eligibility. No persisted notification should remain.
memset(state+9,0,3);memset(state+16,0,56);
SYNC;assert(saves==1 && !schedule(profile));
game[0x60bc64a]=1;success=1;POP;POP;
assert(shows==0 && !state[10] && !schedule(profile) && profile[209]==1);
free(a->data);puts("PASS: session-only notification, restart, previous native popup history, timer gate");
for(int flags=0;flags<8;flags++){
profile[208]=flags&1;profile[209]=(flags>>1)&1;profile[210]=flags>>2;
setup(a,flags==0?81:83);setup(pending,81);setup(live,85);
state[8]=1;grows=shows=saves=0;
assert(SYNC==(flags&1));assert(state[10] && saves==1 && grows==1);verify(a,85);
MERGE;verify(pending,85);SYNC;assert(saves==1);
game[0x60bc64a]=0;POP;assert(!shows);
game[0x60bc64a]=1;success=0;POP;assert(shows==1);
success=1;POP;POP;assert(!state[10] && shows==2);
state[8]=0;assert(SYNC==0);verify(a,81);assert(saves==2);
VIEW;verify(live,81);MERGE;verify(pending,81);POP;assert(shows==2);
packet[48]=SYNC;assert(!packet[48]);checkGrant(packet,comp);assert(regrants==1);assert(saves==2);
assert(profile[208]+2*profile[209]+4*profile[210]==flags);
// Interleave the set and unrelated items, including an ID of a different type.
for(int i=0;i<4;i++){Id item={5001,5083+i};add(a,&item);Id tmp=a->data[2*i];a->data[2*i]=item;a->data[81+i]=tmp;}
Id other={1234,5083};add(a,&other);
assert(SYNC==0);assert(a->count==82 && a->data[81].type==1234);
for(int i=0;i<81;i++){int j=i<77?(i<4?2*i+1:i+4):2*(i-77);assert(a->data[i].id==5002+j);}
free(a->data);free(pending->data);free(live->data);
}
setup(a,85);state[8]=1;shows=saves=0;SYNC;POP;assert(!shows && !saves);verify(a,85);
Id tmp=a->data[1];a->data[1]=a->data[83];a->data[83]=tmp;a->data[81].type=99;state[8]=0;SYNC;assert(a->count==82 && saves==1 && a->data[80].type==99 && a->data[81].id==tmp.id);
free(a->data);setup(a,85);setup(pending,81);
typedef struct {long **data; int count,capacity;} Outfit;
Outfit *outfit=(void*)(profile+0xf0),*guest=(void*)(profile+0x100),*mergeOutfit=(void*)(ctl+0x980);
long objects[86][4]={0};
for(int j=0;j<86;j++) objects[j][3]=5001+j;
long *local[8]={objects[11],objects[2],objects[82],objects[84]};
long *temp[8]={objects[84],objects[2],objects[82],objects[11]};
long *guests[2]={objects[82],objects[84]};
*outfit=(Outfit){local,4,8};*guest=(Outfit){guests,2,2};*mergeOutfit=(Outfit){temp,4,8};
state[8]=1;saves=0;SYNC;MERGE;
assert(outfit->count==4 && mergeOutfit->count==4 && saves==0);
state[8]=0;SYNC;MERGE;
assert(outfit->count==2 && local[0]==objects[11] && local[1]==objects[2] && saves==1);
assert(mergeOutfit->count==2 && temp[0]==objects[2] && temp[1]==objects[11]);
assert(guest->count==2 && guests[0]==objects[82] && guests[1]==objects[84]);
verify(a,81);SYNC;assert(saves==1);
for(int mask4=1;mask4<16;mask4++){
 outfit->count=0;
 for(int k=0;k<4;k++)local[outfit->count++]=objects[mask4&(1<<k)?82+k:k+1];
 saves=0;SYNC;assert(saves==1);int idx4=0;
 for(int k=0;k<4;k++)if(!(mask4&(1<<k)))assert(local[idx4++]==objects[k+1]);
 assert(outfit->count==idx4 && outfit->capacity==8);
 SYNC;assert(saves==1);
}
puts("PASS: mixed outfit, guest, merge and 15 Blueberry combinations");
puts("PASS");
}
