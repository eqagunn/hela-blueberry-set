// Hela - Blueberry Set | eqagunn | MIT
// Freestanding Windows x64. Built with GCC's Microsoft ABI.
using u8 = unsigned char;
using u16 = wchar_t;
static_assert(sizeof(u16)==2);
using u32 = unsigned int;
using u64 = unsigned long long;
typedef void *Handle;
#include "scanner.hpp"
extern "C" u32 GetModuleFileNameW(Handle,u16*,u32);
extern "C" u8 *GetModuleHandleW(const u16*);
extern "C" u32 GetPrivateProfileStringW(const u16*,const u16*,const u16*,u16*,u32,const u16*);
extern "C" int VirtualProtect(void*,u64,u32,u32*);
extern "C" int FlushInstructionCache(Handle,void*,u64);
extern "C" Handle CreateFileW(const u16*,u32,u32,void*,u32,u32,Handle);
extern "C" int WriteFile(Handle,const void*,u32,u32*,void*);
extern "C" int CloseHandle(Handle);
extern "C" void GetLocalTime(u16*);
typedef struct { u64 base,allocation; u32 flags,pad; u64 size; u32 state,protection,type,pad2; } Region;
extern "C" u64 VirtualQuery(const void*,Region*,u64);
struct State {
    u8 *game;
    u8 enabled,ready,pending,busy,logging,reserved,quiet,retry;
    void *controller,*profile;
    u64 ids[5],menu,button,widget;
    u8 maskLogged;
    u8 *targets[SymbolCount];
    u16 ini[1024],log[1024];
    u8 opened;
    bool isBlueberry(u64 name) const {
        for(int i=1;i<=4;++i) if(ids[i]==name) return true;
        return false;
    }
    template<typename Fn> Fn function(Symbol id) const {
        return reinterpret_cast<Fn>(targets[id]);
    }
    u64 lookup(const wchar_t* name) const {
        u64 result{};
        function<void(*)(u64*,const wchar_t*,int)>(Name)(&result,name,1);
        return result;
    }
};
static_assert(__builtin_offsetof(State,targets)==104 && sizeof(State)<=6400,"hook layout");
static inline State *context(void){
    State *s;
    __asm__("mov %0, QWORD PTR [rip+storage]":"=r"(s));
    return s;
}
extern "C" int readable(const void *p,u32 n){
    Region r;
    if((u64)p<65536 || (u64)p>>47 || !VirtualQuery(p,&r,sizeof r)) return 0;
    return r.state==0x1000 && !(r.protection&0x101) && (r.protection&0xee)
        && (u64)p>=r.base && (u64)p+n<=r.base+r.size;
}
static char *put(char *p,const char *s){while(*s)*p++=*s++;return p;}
static char *number(char *p,u32 n,int digits){
    if(n>=10 || digits>1)p=number(p,n/10,digits-1);
    *p++='0'+n%10;
    return p;
}
static void logLine(const char *level,const char *msg){
    State *s=context();
    if(!s->logging)return;
    char line[384];u16 t[8];GetLocalTime(t);
    char *p=number(line,t[0],4);*p++='-';p=number(p,t[1],2);*p++='-';p=number(p,t[3],2);
    *p++=' ';p=number(p,t[4],2);*p++=':';p=number(p,t[5],2);*p++=':';p=number(p,t[6],2);
    p=put(p," [");p=put(p,level);p=put(p,"] ");
    while(*msg && p<line+380)*p++=*msg++;
    p=put(p,"\r\n");
    Handle h=CreateFileW(s->log,s->opened?4u:0x40000000u,1,0,s->opened?4:2,128,0);
    if(h==(Handle)-1){s->logging=0;return;}
    s->opened=1;
    u32 written=0;
    if(!WriteFile(h,line,(u32)(p-line),&written,0)||written!=(u32)(p-line))s->logging=0;
    CloseHandle(h);
}
extern "C" void info(const char *msg){logLine("INFO",msg);}
extern "C" void warning(const char *msg){logLine("WARN",msg);}
static void error(const char *msg){logLine("ERROR",msg);}
extern "C" void counts(const char *name,u32 now,u32 delta,int added){
    if(!context()->logging || !delta)return;
    char buf[128];char *p=put(buf,name);*p++=' ';
    p=number(p,added?now-delta:now+delta,1);p=put(p," -> ");
    p=number(p,now,1);*p=0;info(buf);
}
static int setting(const u16 *section,const u16 *key,const u16 *fallback,const u16 *path){
    u16 buf[16];
    u32 n=GetPrivateProfileStringW(section,key,fallback,buf,16,path);
    if(n==1 && (buf[0]=='0'||buf[0]=='1'))return buf[0]-'0';
    if(n!=4 && n!=5)return -1;
    const u16 *word=n==4?L"true":L"false";
    for(u32 i=0;i<n;i++)if((buf[i]|32)!=word[i])return -1;
    return n==4;
}
static void path(u16 *to,const u16 *dir,u32 len,const u16 *name){
    for(u32 i=0;i<len;i++)to[i]=dir[i];
    do{to[len++]=*name;}while(*name++);
}
extern "C" __attribute__((visibility("hidden"))) void merging(void),component(void),notify(void),outgoing(void),loadLayers(void),
    saveLayers(void),menuActive(void),visibility(void),schedule(void);
typedef struct {u8 *address;void (*hook)(void);const char *name;u8 saved[14];u32 prot;} Site;
static int install(Site *sites,int n){
    int done=0;
    for(int i=0;i<n;i++){
        Site *s=sites+i;if(!s->hook)continue;
        u8 *a=s->address;u32 temp;
        for(int j=0;j<14;j++)s->saved[j]=a[j];
        if(!VirtualProtect(a,14,64,&s->prot))goto fail;
        done=i+1;
        a[0]=255;a[1]=37;
        for(int j=2;j<6;j++)a[j]=0;
        for(int j=0;j<8;j++)a[6+j]=(u64)s->hook>>(8*j);
        if(!VirtualProtect(a,14,s->prot,&temp)||!FlushInstructionCache((Handle)-1,a,14))goto fail;
        continue;
fail:
        error("Installation failed");error(s->name);
        int clean=1;
        while(done){
            Site *prev=sites+--done;if(!prev->hook)continue;
            u8 *dst=prev->address;
            if(!VirtualProtect(dst,14,64,&temp)){clean=0;continue;}
            for(int j=0;j<14;j++)dst[j]=prev->saved[j];
            if(!VirtualProtect(dst,14,prev->prot,&temp))clean=0;
            if(!FlushInstructionCache((Handle)-1,dst,14))clean=0;
        }
        if(clean)warning("Group rolled back");
        else error("Incomplete rollback. Exit and remove the ASI.");
        return 0;
    }
    return 1;
}
static int resolve(Code code,Pattern *p,int id,u8 *address){
    Pattern *q=&p[id];
    if(!address || !inside(code,address,q->size) || !matches(q,address)){
        error("Missing or incompatible target");error(q->name);return 0;
    }
    context()->targets[id]=address;return 1;
}
static int root(Code code,Pattern *p,int id){
    if(p[id].hits!=1){error(p[id].hits?"Ambiguous signature":"Missing signature");error(p[id].name);return 0;}
    return resolve(code,p,id,p[id].found);
}
#define ROOT(id) root(code,p,id)
#define CALL(id,source,end) resolve(code,p,id,relative(p[source].found+(end)))
#define SITE(id,fn) sites[n++]=Site{p[id].found,fn,#fn,{0},0}
static void configure(int mode,int menu){
    Code code=codeSection(context()->game);
    if(!code.size){error("No compatible x64 code section");return;}
    Pattern p[SymbolCount];initPatterns(p);scan(code,p);
    if(!ROOT(Name))return;
    info("Name resolver located");
    Site sites[6];int n=0;
    if(mode>=0){
        int ok=ROOT(Merge)&&ROOT(Send)&&ROOT(Schedule)&&CALL(TimerEnd,Schedule,13);
        if(mode){
            ok=ok&&ROOT(Notify)&&ROOT(Add)&&CALL(Quest,Notify,21)&&CALL(Event,Notify,33)
                &&resolve(code,p,NoticeEnd,p[Notify].found+9+(signed char)p[Notify].found[8]);
            if(ok && relative(context()->targets[Quest]+0xac)!=p[Name].found){
                error("Quest name resolver mismatch");ok=0;
            }
        }else{
            ok=ok&&ROOT(Component)&&CALL(View,Component,13)&&ROOT(Load)&&ROOT(Save)
                &&CALL(Instance,Save,8)&&CALL(Session,Save,16);
        }
        if(ok){
            SITE(Merge,merging);
            if(!mode){SITE(Component,component);}
            SITE(Send,outgoing);
            SITE(Schedule,schedule);
            if(mode){SITE(Notify,notify);}
            else{SITE(Load,loadLayers);SITE(Save,saveLayers);}
            ok=install(sites,n);
        }
        if(ok)info("Gameplay hooks installed");else error("Gameplay group disabled");
    }
    if(menu==1){
        n=0;
        int ok=ROOT(Menu)&&ROOT(Visibility)&&CALL(Broadcast,Menu,12);
        if(ok){
            SITE(Menu,menuActive);SITE(Visibility,visibility);
            ok=install(sites,n);
        }
        if(ok)info("Menu hooks installed");else error("Menu group disabled");
    }
}
// CREATE_NEW never replaces an existing user's configuration.
static void createIni(const u16 *file){
    Handle h=CreateFileW(file,0x40000000u,0,0,1,128,0);
    if(h==(Handle)-1)return;
    u32 written=0;
    WriteFile(h,defaults,sizeof(defaults)-1,&written,0);
    CloseHandle(h);
}
extern "C" int DllMain(Handle self,u32 reason,void *reserved){
    (void)reserved;
    if(reason!=1)return 1;
    State *s=context();
    u32 len=GetModuleFileNameW(self,s->ini,1024);
    if(!len || len>=1024)return 1;
    while(len && s->ini[len-1]!=92)len--;
    if(!len||len+24>=1024)return 1;
    path(s->log,s->ini,len,L"HelaBlueberrySet.log");
    path(s->ini,s->ini,len,L"HelaBlueberrySet.ini");
    createIni(s->ini);
    int mode=setting(L"Patches",L"HaveBlueberrySet",L"true",s->ini);
    int menu=setting(L"Patches",L"HideGetRewardsButton",L"false",s->ini);
    s->logging=setting(L"Misc",L"LogFile",L"false",s->ini)==1;
    info("Hela - Blueberry Set v1.0.0 by eqagunn");
    if(mode<0)warning("Invalid HaveBlueberrySet. Gameplay group skipped.");
    else info(mode?"HaveBlueberrySet=true":"HaveBlueberrySet=false");
    if(menu<0)warning("Invalid HideGetRewardsButton. Menu group skipped.");
    else info(menu?"HideGetRewardsButton=true":"HideGetRewardsButton=false");
    s->enabled=mode==1;
    s->game=GetModuleHandleW(0);
    configure(mode,menu);
    return 1;
}

static constexpr wchar_t layerName[] = L"DataLayer_022C618B4CB01C500B8E609E97B3ADAE";

// Non-owning views of the game's arrays. Only the engine can grow them.
template<class T> struct GameArray {
    T* items;
    int count,capacity;

    bool valid(int limit) const {
        return count>=0 && count<=limit && count<=capacity && (!capacity || items);
    }
    template<class Predicate> int removeIf(Predicate matches) {
        int kept=0;
        for(int i=0;i<count;++i) {
            if(matches(items[i])) continue;
            if(kept!=i) items[kept]=items[i];
            ++kept;
        }
        const int removed=count-kept;
        count=kept;
        return removed;
    }
};
struct Asset { u64 type,name; };
using Assets=GameArray<Asset>;
using Outfit=GameArray<u8*>;
static_assert(sizeof(Asset)==16 && sizeof(Assets)==16 && sizeof(Outfit)==16);

extern "C" int filterOutfit(Outfit* outfit) {
    const auto& state=*context();
    if(state.enabled || !outfit->valid(128) || !outfit->count ||
       !readable(outfit->items,outfit->count*sizeof(u8*))) return 0;
    return outfit->removeIf([&](const u8* item) {
        if((reinterpret_cast<u64>(item)&7) || !readable(item,32)) return false;
        return state.isBlueberry(*reinterpret_cast<const u64*>(item+24));
    });
}

extern "C" void filterLayers(GameArray<u64>* layers,const char* label) {
    const auto& state=*context();
    if(state.enabled || !layers->valid(65536) || !layers->count) return;
    const auto target=state.lookup(layerName);
    if(!target) return;
    const int changed=layers->removeIf([target](u64 name){return name==target;});
    counts(label,layers->count,changed,0);
}

extern "C" int editArray(Assets* assets) {
    const auto& state=*context();
    if(!assets->valid(4096)) return -1;
    if(!state.enabled) {
        return assets->removeIf([&](const Asset& id){
            return id.type==state.ids[0] && state.isBlueberry(id.name);
        });
    }
    const int before=assets->count;
    const auto addUnique=state.function<void(*)(Assets*,const Asset*)>(Add);
    for(int i=1;i<=4;++i) {
        const Asset id{state.ids[0],state.ids[i]};
        addUnique(assets,&id);
    }
    return assets->count-before;
}

struct ProfileView {
    u8* base;
    Assets& unlocked() const { return *reinterpret_cast<Assets*>(base+0xd8); }
    Outfit& equipped() const { return *reinterpret_cast<Outfit*>(base+0xf0); }
    void save() const {
        using SaveFn=void(*)(void*);
        auto table=*reinterpret_cast<SaveFn**>(base);
        table[0x2b8/sizeof(SaveFn)](base);
    }
};

extern "C" void updateProfile(u8* player) {
    auto& state=*context();
    if(state.busy) return;
    struct Guard {
        State& owner;
        explicit Guard(State& s):owner(s) { owner.busy=1; }
        ~Guard() { owner.busy=0; }
    } guard(state);

    if(player!=state.profile) {
        state.profile=player;
        state.pending=state.quiet=state.retry=state.maskLogged=0;
    }
    if(!state.ready) {
        static constexpr wchar_t names[][32]={
            L"PlayerCustomizationDataAsset",
            L"PCA_Hat_BlueBerryWreath",
            L"PCA_FurPattern_Blueberry",
            L"PCA_Neck_BlueBerryNeck",
            L"PCA_BlueberryBackpack"
        };
        for(int i=0;i<5;++i) {
            state.ids[i]=state.lookup(names[i]);
            if(!state.ids[i]) { warning("Skipped update. Invalid asset name."); return; }
        }
        state.ready=1;
    }
    const ProfileView profile{player};
    const int changed=editArray(&profile.unlocked());
    if(changed<0) { warning("Skipped update. Invalid array."); return; }
    counts("UnlockedCustomizations",profile.unlocked().count,changed,state.enabled);
    const int removed=filterOutfit(&profile.equipped());
    counts("Customizations",profile.equipped().count,removed,0);
    if(!changed && !removed) {
        if(!state.quiet) info("No change to the profile.");
        state.quiet=1;
        return;
    }
    if(state.enabled) state.pending=1;
    state.quiet=1;
    profile.save();
    info(state.enabled ? "Added missing pieces. Save requested. Popup pending."
                       : "Removal complete. Profile save requested.");
}

// Inspect the reflected fields of the live menu class. Reject mismatched
// properties before reading a widget pointer from the instance.
template<class T> static T fieldAt(const u8* object,u32 offset) {
    return *reinterpret_cast<const T*>(object+offset);
}
static u8* findButton(u8* menu,u8* type,u64 name) {
    auto field=fieldAt<u8*>(type,0x50);
    for(int left=2048;field && left--;field=fieldAt<u8*>(field,0x18)) {
        if(!readable(field,0x48)) return nullptr;
        if(fieldAt<u64>(field,0x20)!=name) continue;
        if(fieldAt<u32>(field,0x30)!=1 || fieldAt<u32>(field,0x34)!=8) break;
        const auto offset=fieldAt<u32>(field,0x44);
        if(offset<0x28 || offset>0x10000 || offset%8 || !readable(menu+offset,8)) break;
        auto button=fieldAt<u8*>(menu,offset);
        if(!button || reinterpret_cast<u64>(button)%8 || !readable(button,32)) break;
        if(fieldAt<u64>(button,24)!=name || !readable(fieldAt<u8*>(button,0),0x2c8)) break;
        return button;
    }
    return nullptr;
}
extern "C" void collapseButton(u8* menu) {
    auto& state=*context();
    if(!state.button || !state.menu) {
        state.menu=state.lookup(L"W_Menu_Buttons_C");
        state.button=state.lookup(L"BTN_Subscribe");
    }
    auto type=fieldAt<u8*>(menu,16);
    if(!type || !state.menu || fieldAt<u64>(type,24)!=state.menu) return;
    state.widget=0;
    auto button=state.button ? findButton(menu,type,state.button) : nullptr;
    if(!button) { warning("Menu matched. BTN_Subscribe lookup failed."); return; }
    state.widget=reinterpret_cast<u64>(button);
    using SetVisibility=void(*)(u8*,u8);
    fieldAt<SetVisibility>(fieldAt<u8*>(button,0),0x2c0)(button,1);
    info("BTN_Subscribe collapse requested.");
}
