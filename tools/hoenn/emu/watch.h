// Watches a test run for staging mistakes, frame by frame, so any existing test script
// doubles as a check of its scenes' animation (Dec 22 event review).
//
// Turned on by HNS_WATCH=DIR. DIR/syms.txt holds the addresses it needs ("name hex" lines,
// written by watch_syms.py from the ROM's .elf). Everything goes to DIR/log.txt, one line per
// finding, with pictures in DIR:
//   TEXT     every page of dialogue, pictured the moment it's dismissed (gives a picture per box)
//   VANISH   a person or Pokemon on a lit screen stopped being drawn without a fade
//   POPIN    one appeared on a lit screen
//   WALL     one stepped onto a blocked tile
//   OVERLAP  two visible ones shared a tile for a third of a second
//   NOFACE   the one you're talking to looks away from you
// They're candidates, not verdicts: a DIGLETT popping up is right, a grunt blinking out isn't.
// Offsets are struct ObjectEvent's, Sprite's and ScriptContext's (include/global.fieldmap.h,
// gflib/sprite.h, include/script.h).
#include <stdint.h>
#include <time.h>

#define W_OBJS 16
#define W_PRINTER_STATE 36  // offsetof(struct TextPrinter, state), include/text.h
#define W_STATE_CLEAR 2     // RENDER_STATE_CLEAR and _SCROLL_START: waiting for A
#define W_STATE_SCROLL_START 3
#define W_FADED 12   // luma spread below this = the screen is black, white or nearly so

struct WObj { int active, seen, gfx, local, map, x, y, sx, sy, player, face; };
static struct {
    int on; char dir[200]; FILE* log; color_t* buf; color_t prev[256*160];
    struct WObj o[W_OBJS]; int have, same; uint32_t layout, lastPage; int overlap[W_OBJS][W_OBJS];
    uint32_t objs, spr, sb1, layoutPtr, header, main, cb2ow, str4, printers, ctx, backup, last, status;
} w;

static uint32_t w_sym(const char* name) {
    char f[256], n[64]; unsigned long v; snprintf(f,sizeof f,"%s/syms.txt",w.dir);
    FILE* fp=fopen(f,"r"); if(!fp) return 0;
    while (fscanf(fp,"%63s %lx",n,&v)==2) if(!strcmp(n,name)) { fclose(fp); return v; }
    fclose(fp); return 0;
}
static void watch_init(color_t* buf) {
    const char* d=getenv("HNS_WATCH"); if(!d||!*d) return;
    snprintf(w.dir,sizeof w.dir,"%s",d); w.buf=buf;
    w.objs=w_sym("gObjectEvents"); w.spr=w_sym("gSprites"); w.header=w_sym("gMapHeader"); w.main=w_sym("gMain");
    w.cb2ow=w_sym("CB2_Overworld")&~1u; w.str4=w_sym("gStringVar4"); w.printers=w_sym("sFirstTextPrinter");
    w.ctx=w_sym("sGlobalScriptContext"); w.status=w_sym("sGlobalScriptContextStatus");
    w.backup=w_sym("gBackupMapLayout"); w.last=w_sym("gSpecialVar_LastTalked"); w.sb1=w_sym("gSaveBlock1Ptr");
    if(!w.objs||!w.spr||!w.main) { fprintf(stderr,"HNS_WATCH: no usable syms.txt\n"); return; }
    char f[256]; snprintf(f,sizeof f,"%s/log.txt",w.dir); w.log=fopen(f,"a"); w.on=w.log!=NULL;
}
static void watch_reset(void) { w.have=0; w.same=0; memset(w.overlap,0,sizeof w.overlap); }

static int w_lit(const color_t* b) {   // is there a picture, or is the screen faded out?
    int lo=999, hi=0;
    for (int y=4;y<112;y+=6) for (int x=4;x<236;x+=6) {  // above the text box
        uint32_t p=b[y*256+x]; int l=((p&255)+((p>>8)&255)+((p>>16)&255))/3; if(l<lo)lo=l; if(l>hi)hi=l; }
    return hi-lo>W_FADED*4;
}
static void w_name(char* out, const char* tag) {
    static int n; struct timespec t; clock_gettime(CLOCK_REALTIME,&t);
    snprintf(out,64,"%010ld%03ld_%03d_%s.png",(long)t.tv_sec,t.tv_nsec/1000000,n++%1000,tag);
}
static void w_shot(struct mCore* c, color_t* b, const char* tag, char* name) {
    char f[300]; w_name(name,tag); snprintf(f,sizeof f,"%s/%s",w.dir,name); shot(c,b,f);
}
static int w_overworld(struct mCore* c) { return (c->rawRead32(c,w.main+4,-1)&~1u)==w.cb2ow; }

static void w_report(struct mCore* c, const char* tag, struct WObj* o, struct WObj* p) {
    char a[64], b[64]; int script=c->rawRead8(c,w.status,-1)!=2;
    w_shot(c,w.prev,tag,a); w_shot(c,w.buf,tag,b);
    fprintf(w.log,"%s map=%04x gfx=%d local=%d at=%d,%d screen=%d,%d script=%08x running=%d other=%d %s %s\n",tag,o->map,o->gfx,o->local,
        o->x,o->y,o->sx,o->sy,(unsigned)c->rawRead32(c,w.ctx+8,-1),script,p?p->local:-1,a,b); fflush(w.log);
}
static void watch_frame(struct mCore* c) {
    if(!w.on) return;
    if(!w_overworld(c)) { watch_reset(); return; }
    uint32_t layout=c->rawRead32(c,w.header,-1);
    if(layout!=w.layout) { w.layout=layout; watch_reset(); }
    int bw=c->rawRead32(c,w.backup,-1); uint32_t grid=c->rawRead32(c,w.backup+8,-1);
    struct WObj now[W_OBJS];
    int lit=-1;
    for(int i=0;i<W_OBJS;i++) {
        uint32_t a=w.objs+0x24*i, bits=c->rawRead32(c,a,-1); struct WObj* n=&now[i]; struct WObj* o=&w.o[i];
        memset(n,0,sizeof *n); n->active=bits&1; if(!n->active) continue;
        n->gfx=c->rawRead16(c,a+4,-1); n->local=c->rawRead8(c,a+8,-1); n->map=c->rawRead8(c,a+10,-1)<<8|c->rawRead8(c,a+9,-1);
        n->x=(int16_t)c->rawRead16(c,a+0x10,-1); n->y=(int16_t)c->rawRead16(c,a+0x12,-1); n->player=(bits>>16)&1; n->face=c->rawRead8(c,a+0x18,-1)&15;
        uint32_t s=w.spr+0x44*c->rawRead8(c,a+0x23,-1);
        int inv=(bits>>13)&1 || (c->rawRead8(c,s+0x3E,-1)&4); 
        n->sy=c->rawRead8(c,s,-1); if(n->sy>=160) n->sy-=256;
        n->sx=c->rawRead16(c,s+2,-1)&511; if(n->sx>=256) n->sx-=512;
        n->seen=!inv && n->sx>-4 && n->sx<220 && n->sy>-12 && n->sy<136;
        if(!w.have||n->player) continue;
        if(o->active&&o->local==n->local&&o->map==n->map&&(o->x!=n->x||o->y!=n->y)&&n->seen&&abs(o->x-n->x)+abs(o->y-n->y)==1&&n->x>=0&&n->x<bw&&n->local<200) {
            if(c->rawRead16(c,grid+2*(n->x+n->y*bw),-1)&0xC00) if(lit<0?(lit=w_lit(w.buf)):lit) w_report(c,"WALL",n,NULL);
        }
    }
    if(w.have && w.same>40) for(int i=0;i<W_OBJS;i++) {
        struct WObj *o=&w.o[i], *n=&now[i]; if(o->player||n->player) continue;
        int samebody=o->active&&n->active&&o->local==n->local&&o->map==n->map;
        if(o->seen && !(samebody&&n->seen) && (!samebody||(n->sx>-4&&n->sx<220&&n->sy>-12&&n->sy<136)) && w_lit(w.prev)&&w_lit(w.buf)) w_report(c,"VANISH",o,NULL);
        if(n->seen && n->sx>8&&n->sx<208&&n->sy>4&&n->sy<124 && !(samebody&&o->seen) && w_lit(w.buf)&&w_lit(w.prev)) w_report(c,"POPIN",n,NULL);
    }
    if(w.have) for(int i=0;i<W_OBJS;i++) for(int j=i+1;j<W_OBJS;j++) {
        int hit=now[i].seen&&now[j].seen&&now[i].x==now[j].x&&now[i].y==now[j].y&&now[i].local<240&&now[j].local<240;
        if(now[i].player||now[j].player) hit=hit||(now[i].seen&&now[j].seen&&now[i].x==now[j].x&&now[i].y==now[j].y&&now[i].local!=254&&now[j].local!=254&&now[i].local!=0xF0);
        w.overlap[i][j]=hit?w.overlap[i][j]+1:0;
        if(w.overlap[i][j]==20 && w_lit(w.buf)) w_report(c,"OVERLAP",now[i].player?&now[j]:&now[i],now[i].player?&now[i]:&now[j]);
    }
    memcpy(w.o,now,sizeof now); w.have=1; w.same++;
    memcpy(w.prev,w.buf,sizeof w.prev);
}
// Called just before a key goes down: a picture of the box that's about to be dismissed.
static void watch_press(struct mCore* c, int keys) {
    if(!w.on||!(keys&3)||!w_overworld(c)) return;
    if(c->rawRead8(c,w.str4,-1)==0xFF) return;
    if(c->rawRead8(c,w.status,-1)==2) { w.lastPage=0; return; }
    // Which page is up: the printer's place in the string while it waits for a key, or, once
    // it's done (HnS frees finished printers), the string itself. Mid-print, there's no page yet.
    uint32_t printer=c->rawRead32(c,w.printers,-1), page=0;
    if(printer) {
        int state=c->rawRead8(c,printer+W_PRINTER_STATE,-1);
        if(state!=W_STATE_CLEAR&&state!=W_STATE_SCROLL_START) return;
        page=c->rawRead32(c,printer,-1);
    } else for(int i=0;i<999;i++) { int b=c->rawRead8(c,w.str4+i,-1); page=page*31+b; if(b==0xFF) break; }
    if(page==w.lastPage) return;
    w.lastPage=page;
    char a[64]; w_shot(c,w.buf,"TEXT",a);
    int last=c->rawRead16(c,w.last,-1);
    fprintf(w.log,"TEXT layout=%08x script=%08x data=%08x page=%d talked=%d %s ",(unsigned)w.layout,(unsigned)c->rawRead32(c,w.ctx+8,-1),
        (unsigned)c->rawRead32(c,w.ctx+0x64,-1),printer?(int)(page-w.str4):-1,last,a);
    for(int i=0;i<999;i++){int b=c->rawRead8(c,w.str4+i,-1); fprintf(w.log,"%02x",b); if(b==0xFF)break;} fprintf(w.log,"\n"); fflush(w.log);
    struct WObj* p=NULL; for(int i=0;i<W_OBJS;i++) if(w.o[i].active&&w.o[i].player) p=&w.o[i];
    if(p) for(int i=0;i<W_OBJS;i++) { struct WObj* o=&w.o[i]; if(!o->seen||o->player||o->local!=last) continue;
        int dx=p->x-o->x, dy=p->y-o->y; if(abs(dx)+abs(dy)!=1) continue;
        int want=dy>0?1:dy<0?2:dx<0?3:4; if(o->face!=want) w_report(c,"NOFACE",o,NULL); }
}
