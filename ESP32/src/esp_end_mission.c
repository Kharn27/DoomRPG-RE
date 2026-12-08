#include "esp_end_mission.h"
#include "esp_native_crisp_font.h"
#include "esp_map_catalog.h"
#include <string.h>

/* Generated geometry/digests from artwork/end_mission/manifest.json and
 * SHA256SUMS_BMP.txt. Host compares all entries against those sources. */
static const EspEndMissionAsset assets[ESP_EM_ASSETS]={
    {"uac_badge",96,0,129,23,"42e7ed576d55a6bee2164be5bc86d40a97be2df17ba71f8c9de7beebe38757f7"},
    {"lamp_top_left",19,1,63,18,"2d11f5da2d2896711db6e7aa922b950a914430c0df8b93a53988c7e9b6db13f6"},
    {"lamp_top_right",239,1,60,18,"cfe437b8da9c11a7e7049f0308ea92211539cfcbc6d55884bcd207904a5e41ee"},
    {"title_fin_de_niveau",29,20,263,36,"36ac583b20882f14d42beb0b6d837fb68c6e3827c80afe8233d180839aa0173f"},
    {"flag_uac",10,52,29,100,"aac2e9a99b55813ce6373dd7e99a80aa56e4ddac86413a63c37417eb15a8e4d2"},
    {"window_mars",282,52,31,102,"8c389d7cc1e9ef3bcfc70227ff0ddb1979c916cc7bda24bb9a74d65c1682465c"},
    {"lamp_side_left",13,156,19,12,"1961cbd4c531e4190099e548141acd7056244092b3ea02c4f5a9a34686b3330b"},
    {"lamp_side_right",289,156,21,12,"5050be96ab304cb0f72ee1e21b1711c8e263cc3ca33355c897945977ed112828"},
    {"banner_mission_accomplie",22,163,277,40,"3b51b363ba06990d196dd58b24d1a3b40a28d888dcf14fd85c0ea4ad89fad0db"},
    {"button_continue",69,202,182,37,"d3914d0d3f1711a746db60fa6332cf7f3dd4097a2a1ecdd0e2f6e0d266026e3a"},
    {"row_time",51,54,219,17,"224c9c86fa5a41b9966c290a1e4c1205c5d70f27fdec7f05022065f90e83ca92"},
    {"row_enemies",51,71,219,17,"181fbb0570d1aa1c3ead8fc18112aa1adf9b5d6912e6780ab315dd4de59d680a"},
    {"row_secrets",51,88,219,16,"4159bd6e56dc8e6b44ef58e8caff11ec5791f69bc39194a963c490fbaa444438"},
    {"row_items",51,104,219,18,"65594acc20dcc1937d036985f3d22c2b25a5e752b1522fa8f8e7c1c1dce142ef"},
    {"row_xp",51,126,219,16,"fd824b80eb4927b85b73c8f8a932ed7cff95df226804bbb6ab4e08c085188431"},
    {"row_credits",51,142,219,17,"ea7a47145337a7b0b59f84b596323bab60df2ebff967a1f7b89e7cd5870ec9ba"},
    {"separator",52,122,216,4,"ea08a7b37f9886040c1b0b81ad43c507514d75aa70cdb0f01d418951f4ea6ccf"},
    {"stats_panel_frame",40,52,240,112,"756f1e10da96308cbfd0ccf0c4575200055a84078651677e98920ee582adfdb6"},
    {"frame_top",0,0,320,54,"3d030d2fce73e78baec63891b2da9e5559bab6262de327bed2908cf3b7867139"},
    {"frame_left",0,54,47,110,"e0be2a91256eaa5f358020d8aceed85af8cc66a6f7738bc03e49cdee4e9a14e4"},
    {"frame_right",274,54,46,110,"9f6dbb843871cb3580cc74c5759d4791f75f4d720404aaf5c2eac569f07817ab"},
    {"frame_bottom",0,164,320,76,"70cbafddfe1eebc000c782483b00b2ac52130a35057c7523374f80ff8522ad7b"},
    {"icon_time",61,54,18,16,"ed747d0ca697f9b4b5c142fab5f09440399a7ab82a511161cc2a4540950a0be8"},
    {"icon_enemies",61,72,19,15,"4eaac03531a3a340d05aa1c91841c5ec3f3e9ac331d1d595365efbd740485e56"},
    {"icon_secrets",60,89,20,14,"a89bc5a5f7854212c4148db8be1edc04b2b72bb18f49b97d323c65cf0ec3a3d4"},
    {"icon_items",60,105,21,15,"42abed609c6010a9d13366220876242917c8d41a962dd1beea5363bf047048cc"},
    {"icon_xp",60,127,22,14,"3d1b4cd50434908daa4d077925757bb9c62acb5777d0705c5c28639c8851dbea"},
    {"icon_credits",59,143,21,15,"79a981e9cf029f14d235eb87d090921393ccec415b2d15e86056c3e1f9a5d1b4"},
    {"icon_play",99,210,17,17,"fe7d92d3b67c484458becd3a1a77d2a7e55b8094103b812a4a4609e6f105d892"},
};
static const int centers[6]={62,79,96,113,133,149};
enum { LABEL_X=88, VALUE_RIGHT=262,
       BUTTON_X=69, BUTTON_Y=202,
       BUTTON_W=182, BUTTON_H=37,
       CONTINUE_X=173, CONTINUE_Y=219 };
_Static_assert(sizeof(EspEndMissionScratch)==6400U,"eight physical rows + one BGRA row");
const EspEndMissionAsset* EspEndMission_asset(unsigned index) {
    return index<ESP_EM_ASSETS ? &assets[index] : NULL;
}
int EspEndMission_hitPhysical(int x,int y) {
    return x>=BUTTON_X && x<BUTTON_X+BUTTON_W && y>=BUTTON_Y && y<BUTTON_Y+BUTTON_H;
}
static void resetResult(EspEndMissionResult* r) {
    if(r){memset(r,0,sizeof(*r));r->failedAsset=-1;}
}
static int fail(EspEndMissionResult* r,int code,int asset) {
    if(r){r->error=code;r->failedAsset=asset;}return 0;
}
static void service(const EspEndMissionIo* io) {
    if(io->service)io->service(io->context);
}
static int openAsset(const EspEndMissionIo* io,const EspEndMissionAsset* a,EspUacBmp32* bmp) {
    uint32_t size=0;
    if(!io->open(io->context,a->id,&size))return ESP_EM_OPEN;
    if(!EspUacBmp32_open(bmp,io->read,io->context,size,a->w,a->h))return ESP_EM_HEADER;
    return ESP_EM_OK;
}
int EspEndMission_preflight(const EspEndMissionIo* io,uint8_t* scratch,size_t capacity,
                            EspEndMissionResult* r) {
    unsigned i;
    resetResult(r);
    if(!io||!io->open||!io->read||!io->close||!io->verify||!scratch||capacity<1280U)
        return fail(r,ESP_EM_INVALID,-1);
    for(i=0;i<ESP_EM_ASSETS;++i){
        EspUacBmp32 bmp;
        int e=openAsset(io,&assets[i],&bmp);
        if(e==ESP_EM_OK && !io->verify(io->context,assets[i].sha256,scratch,capacity))
            e=ESP_EM_HASH;
        io->close(io->context); /* also on failed open/header/hash */
        if(e!=ESP_EM_OK)return fail(r,e,(int)i);
        if(r)++r->validated;
        service(io);
    }
    return 1;
}
/* Same mask as HUB crisp5x7. Native physical scaling: 7x12 ink, eight
 * pixels advance; only reduce horizontal advance for extreme values.
 * All coordinates half-open. No hidden text clips or overdraw on icons. */
static int textLength(const char* s) {
    int n=0;
    uint8_t glyph[7];
    if(!s)return -1;
    while(n<16 && s[n]){if(!crispRows(s[n],glyph))return -1;++n;}
    return n==16 ? -1:n;
}
static int width(int len,int advance){return len?len*advance-1:0;}
static int rowAdvance(int labels,int values) {
    int a;
    for(a=8;a>=6;--a)
        if(width(labels,a)+width(values,a)+6<=VALUE_RIGHT-LABEL_X)return a;
    return 0;
}
static int reportValid(const EspEndMissionReport* r) {
    int i,n;
    if(!r)return 0;
    for(i=0;i<6;++i){
        int l=textLength(r->labels[i]),v=textLength(r->values[i]);
        if(l<0||v<0||!rowAdvance(l,v))return 0;
    }
    n=textLength(r->continueText);
    return n>=0 && width(n,10)<=112;
}
static void paintText(uint16_t* dst,int bandTop,int bandRows,const char* s,
                      int left,int centerY,int advance,int height,uint16_t color) {
    int y,gi;
    const int top=centerY-height/2;
    const int inkW=advance-1;
    for(gi=0;s[gi];++gi){
        uint8_t glyph[7];
        if(!crispRows(s[gi],glyph))return;
        for(y=0;y<height;++y){
            const int py=top+y;
            int x;
            if(py<bandTop||py>=bandTop+bandRows)continue;
            for(x=0;x<inkW;++x){
                const int px=left+gi*advance+x;
                if(px>=0&&px<ESP_EM_WIDTH&&
                   (glyph[y*7/height] & (1U<<(4-x*5/inkW))))
                    dst[(py-bandTop)*ESP_EM_WIDTH+px]=color;
            }
        }
    }
}
static void paintReport(uint16_t* dst,int top,int n,const EspEndMissionReport* r) {
    int i;
    for(i=0;i<6;++i){
        int l=textLength(r->labels[i]),v=textLength(r->values[i]);
        int a=rowAdvance(l,v);
        if(centers[i]+6<=top||centers[i]-6>=top+n)continue;
        paintText(dst,top,n,r->labels[i],LABEL_X,centers[i],a,12,0xdf3fU);
        paintText(dst,top,n,r->values[i],VALUE_RIGHT-width(v,a),centers[i],a,12,0xbf5fU);
    }
    if(CONTINUE_Y+7>top&&CONTINUE_Y-7<top+n)
        paintText(dst,top,n,r->continueText,CONTINUE_X-width(textLength(r->continueText),10)/2,
                  CONTINUE_Y,10,14,0xffbdU);
}
int EspEndMission_render(const EspEndMissionIo* io,const EspEndMissionReport* report,
                         EspEndMissionScratch* work,EspEndMissionResult* r) {
    int top;
    resetResult(r);
    if(!io||!io->open||!io->read||!io->close||!io->present||!work)
        return fail(r,ESP_EM_INVALID,-1);
    if(!reportValid(report))return fail(r,ESP_EM_TEXT,-1);
    for(top=0;top<ESP_EM_HEIGHT;top+=ESP_EM_ROWS){
        const int n=ESP_EM_HEIGHT-top<ESP_EM_ROWS?ESP_EM_HEIGHT-top:ESP_EM_ROWS;
        unsigned i;
        memset(work->pixels,0,(size_t)n*ESP_EM_WIDTH*sizeof(uint16_t));
        for(i=0;i<ESP_EM_ASSETS;++i){
            const EspEndMissionAsset* a=&assets[i];
            const int first=top>(int)a->y?top:(int)a->y;
            const int end=top+n<(int)a->y+a->h?top+n:(int)a->y+a->h;
            EspUacBmp32 bmp;
            int e,y;
            if(first>=end)continue;
            e=openAsset(io,a,&bmp);
            /* BMP bottom-up: descending top rows are contiguous SD reads.
             * Destination rows remain top-down. No file lives over a pump/LCD write. */
            if(e==ESP_EM_OK){
                for(y=end-1;y>=first;--y){
                    if(!EspUacBmp32_blendRow(&bmp,io->read,io->context,
                          (uint16_t)(y-a->y),a->x,1U,
                          work->pixels+(y-top)*ESP_EM_WIDTH,ESP_EM_WIDTH,
                          work->row,sizeof(work->row))){
                        e=ESP_EM_READ;break;
                    }
                }
            }
            io->close(io->context);
            if(e!=ESP_EM_OK)return fail(r,e,(int)i);
            if(r)r->drawnMask|=1UL<<i;
            service(io);
        }
        paintReport(work->pixels,top,n,report);
        if(!io->present(io->context,(uint16_t)top,(uint16_t)n,work->pixels))
            return fail(r,ESP_EM_PRESENT,-1);
        if(r)++r->bands;
        service(io);
    }
    return 1;
}

/* P2: exact opaque background from build-time BMP composition, memory-mapped
 * read-only app flash. No SD asset reader, no decoder and no full RAM image. */
int EspEndMission_renderFlash(const EspEndMissionIo* io,
                             const EspEndMissionReport* report,
                             const uint16_t* background,size_t pixelCount,
                             uint16_t* strip,size_t stripPixels,
                             EspEndMissionResult* r) {
    int top;
    resetResult(r);
    if(!io||!io->present||!background||!strip||
       pixelCount!=(size_t)ESP_EM_WIDTH*ESP_EM_HEIGHT||
       stripPixels<(size_t)ESP_EM_WIDTH*ESP_EM_ROWS)
        return fail(r,ESP_EM_INVALID,-1);
    if(!reportValid(report))return fail(r,ESP_EM_TEXT,-1);
    for(top=0;top<ESP_EM_HEIGHT;top+=ESP_EM_ROWS){
        const int n=ESP_EM_HEIGHT-top<ESP_EM_ROWS?ESP_EM_HEIGHT-top:ESP_EM_ROWS;
        memcpy(strip,background+(size_t)top*ESP_EM_WIDTH,
               (size_t)n*ESP_EM_WIDTH*sizeof(uint16_t));
        paintReport(strip,top,n,report);
        if(!io->present(io->context,(uint16_t)top,(uint16_t)n,strip))
            return fail(r,ESP_EM_PRESENT,-1);
        if(r)++r->bands;
        service(io);
    }
    if(r)r->drawnMask=(1UL<<ESP_EM_ASSETS)-1UL;
    return 1;
}

/* Canonical little-endian bytes on ESP32 (and the little-endian host oracle).
 * CRC before text mutation: reject stale/damaged bands before sending them. */
static uint32_t stripCrc(const uint8_t* bytes,size_t count) {
    uint32_t crc=0xffffffffU;
    size_t i;
    for(i=0;i<count;++i){
        unsigned j;
        crc^=bytes[i];
        for(j=0;j<8;++j)
            crc=(crc>>1)^(0xedb88320U & (0U-(crc&1U)));
    }
    return crc^0xffffffffU;
}
typedef void (*StripPaint)(uint16_t*,int,int,const void*);
static int renderSd(const EspEndMissionIo* io,const char* name,
                           const void* report,StripPaint paint,unsigned assetsCount,
                           const uint32_t* crc,size_t crcCount,
                           uint16_t* strip,size_t stripPixels,
                           EspEndMissionResult* r,EspEndMissionBandTiming* timing) {
    uint32_t size=0;
    int top,error=ESP_EM_OK;
    resetResult(r);
    if(!io||!io->open||!io->read||!io->close||!io->present||!crc||!strip||
       crcCount!=ESP_EM_HEIGHT/ESP_EM_ROWS||
       stripPixels<(size_t)ESP_EM_WIDTH*ESP_EM_ROWS)
        return fail(r,ESP_EM_INVALID,-1);
    if(!io->open(io->context,name,&size))error=ESP_EM_OPEN;
    else if(size!=(uint32_t)ESP_EM_WIDTH*ESP_EM_HEIGHT*2U)error=ESP_EM_HEADER;
    if(error==ESP_EM_OK){
        for(top=0;top<ESP_EM_HEIGHT;top+=ESP_EM_ROWS){
            const size_t bytes=(size_t)ESP_EM_ROWS*ESP_EM_WIDTH*2U;
            if(!io->read(io->context,(uint32_t)top*ESP_EM_WIDTH*2U,strip,bytes)){
                error=ESP_EM_READ;break;
            }
            uint32_t at=timing&&timing->nowUs?timing->nowUs():0;
            const int crcOk=stripCrc((const uint8_t*)strip,bytes)==crc[top/ESP_EM_ROWS];
            if(timing&&timing->nowUs)timing->crcUs+=timing->nowUs()-at;
            if(!crcOk){error=ESP_EM_HASH;break;}
            at=timing&&timing->nowUs?timing->nowUs():0;
            paint(strip,top,ESP_EM_ROWS,report);
            if(timing&&timing->nowUs)timing->composeUs+=timing->nowUs()-at;
            if(!io->present(io->context,(uint16_t)top,ESP_EM_ROWS,strip)){
                error=ESP_EM_PRESENT;break;
            }
            if(r)++r->bands;
            service(io);
        }
    }
    io->close(io->context);
    if(error!=ESP_EM_OK)return fail(r,error,-1);
    if(r)r->drawnMask=(1UL<<assetsCount)-1UL;
    return 1;
}

static void paintEnd(uint16_t* p,int y,int n,const void* report){
    paintReport(p,y,n,(const EspEndMissionReport*)report);
}
int EspEndMission_renderSd(const EspEndMissionIo* io,const EspEndMissionReport* report,
                           const uint32_t* crc,size_t count,uint16_t* strip,size_t capacity,
                           EspEndMissionResult* r){
    return EspEndMission_renderBands(io,report,crc,count,strip,capacity,r,NULL);
}
int EspEndMission_renderBands(const EspEndMissionIo* io,const EspEndMissionReport* report,
                           const uint32_t* crc,size_t count,uint16_t* strip,size_t capacity,
                           EspEndMissionResult* r,EspEndMissionBandTiming* timing){
    if(timing){timing->crcUs=0;timing->composeUs=0;}
    if(!reportValid(report)){resetResult(r);return fail(r,ESP_EM_TEXT,-1);}
    return renderSd(io,"end_mission_background",report,paintEnd,ESP_EM_ASSETS,
                    crc,count,strip,capacity,r,timing);
}
/* Catalog IDs, not the BSP gameplayLoadMapId. No map-specific image.
 * The Entrance footer remains byte-identical to V2. Other maps use one
 * four-action strip with identical geometry for painting and hit testing. */
static const char* const deathLocations[ESP_MAP_CATALOG_COUNT][2]={
    {"ENTRANCE",""},{"SECTOR 1",""},{"SECTOR 2",""},{"SECTOR 3",""},
    {"SECTOR 4",""},{"SECTOR 5",""},{"SECTOR 6",""},{"SECTOR 7",""},
    {"JUNCTION",""},{"JUNCTION","DESTROYED"},{"ITEMS",""},
    {"REACTOR",""},{"ENDGAME",""}
};
void EspPlayerDeath_formatCause(unsigned cause,const char* name,
                                char first[13],char second[13]){
    unsigned i;
    if(!first||!second)return;
    strcpy(first,"UNKNOWN");second[0]=0;
    if(cause==ESP_PLAYER_DEATH_CAUSE_BARREL){
        strcpy(first,"BARREL");
        strcpy(second,"EXPLOSION");
    }else if(cause==ESP_PLAYER_DEATH_CAUSE_MONSTER){
        strcpy(first,"KILLED BY");
        strcpy(second,"MONSTER");
        if(!name||!name[0])return;
        /* All accepted names fit the 12-glyph cause line. No guessed
         * abbreviation or invalid glyph may make the screen fall back. */
        for(i=0;i<13U&&name[i];++i){
            char c=name[i];
            if(c>='a'&&c<='z')c=(char)(c-'a'+'A');
            if(!((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c==' '||c=='-'))return;
        }
        if(i==0U||i>12U)return;
        for(i=0;name[i];++i){
            char c=name[i];
            second[i]=(c>='a'&&c<='z')?(char)(c-'a'+'A'):c;
        }
        second[i]=0;
    }
}
static int deathMapValid(uint8_t mapId){
    return mapId>=ESP_MAP_CATALOG_FIRST_ID&&mapId<=ESP_MAP_CATALOG_LAST_ID;
}
const char* EspPlayerDeath_locationLine(uint8_t mapId,unsigned line){
    if(!deathMapValid(mapId)||line>1)return NULL;
    return deathLocations[mapId-ESP_MAP_CATALOG_FIRST_ID][line];
}
enum { DEATH_FOOT_LEFT=16,DEATH_FOOT_RIGHT=304,DEATH_FOOT_TOP=194,
       DEATH_FOOT_BOTTOM=228,DEATH_BUTTON_TOP=200,DEATH_BUTTON_BOTTOM=223 };
static const struct { int left,right,action; } deathButtons[4]={
    {20,87,3},{91,158,1},{162,229,2},{233,300,4}
};
int EspPlayerDeath_hitPhysical(int x,int y,uint8_t mapId){
    unsigned i;
    if(!deathMapValid(mapId)||y<DEATH_BUTTON_TOP||y>=DEATH_BUTTON_BOTTOM)return 0;
    if(mapId==ESP_MAP_ID_INTRO){
        if(x>=32&&x<135)return 3;
        if(x>=140&&x<220)return 1;
        if(x>=224&&x<293)return 4;
        return 0;
    }
    for(i=0;i<4;++i)
        if(x>=deathButtons[i].left&&x<deathButtons[i].right)return deathButtons[i].action;
    return 0;
}
static const int deathX[9]={60,60,60,60,60,263,263,263,263};
static const int deathY[9]={123,131,143,151,165,125,138,152,166};
static int deathValid(const EspPlayerDeathReport* r){
    int i;
    if(!r||r->loadEnabled>1||r->retryEnabled>1||!deathMapValid(r->mapId)||
       r->junctionEnabled>1||r->junctionConfirm>1||
       (r->mapId==ESP_MAP_ID_INTRO&&r->junctionEnabled)||
       (r->junctionConfirm&&(!r->junctionEnabled||r->mapId<10U)))return 0;
    for(i=0;i<9;++i){
        int n=textLength(r->lines[i]);
        if(n<0||n>(i<5?12:7))return 0;
    }
    return 1;
}
static void dimButton(uint16_t* p,int top,int n,int left,int right){
    int y,x;
    for(y=top;y<top+n;++y)if(y>=200&&y<223)
        for(x=left;x<right;++x){
            uint16_t* q=p+(y-top)*ESP_EM_WIDTH+x;
            *q=(uint16_t)((*q>>1)&0x7befU);
        }
}
/* Four-action plates are precomposed on SD. Only availability and the
 * late-Junction confirmation may modify the baked pixels. */
static void paintDeathFooter(uint16_t* p,int top,int n,const EspPlayerDeathReport* r){
    int y,x;
    if(!r->retryEnabled)dimButton(p,top,n,20,87);
    if(!r->loadEnabled)dimButton(p,top,n,91,158);
    if(!r->junctionEnabled)dimButton(p,top,n,162,229);
    if(r->junctionConfirm){
        for(y=top;y<top+n;++y)if(y>=200&&y<223)
            for(x=162;x<229;++x){
                uint16_t* q=p+(y-top)*ESP_EM_WIDTH+x;
                const uint16_t v=*q;
                /* Red highlight, preserving original plate texture and
                 * keeping its white JUNCTION lettering readable. */
                if((v&0xf800U)<0xc000U)
                    *q=(uint16_t)(((v>>1)&0x7befU)|0x7800U);
            }
        paintText(p,top,n,"CONFIRM",(162+229-width(7,6))/2,203,6,7,0xffffU);
    }
}
static void paintDeath(uint16_t* p,int top,int n,const void* report){
    const EspPlayerDeathReport* r=(const EspPlayerDeathReport*)report;
    int i;
    for(i=0;i<9;++i){
        int x=deathX[i];
        if(i>=5)x=306-width(textLength(r->lines[i]),6);
        paintText(p,top,n,r->lines[i],x,deathY[i]+3,6,7,i<2?0xfac9U:0xf6f9U);
    }
    if(r->mapId==ESP_MAP_ID_INTRO){
        if(!r->retryEnabled)dimButton(p,top,n,32,135);
        if(!r->loadEnabled)dimButton(p,top,n,140,220);
    }else if(top<DEATH_FOOT_BOTTOM&&top+n>DEATH_FOOT_TOP)paintDeathFooter(p,top,n,r);
}
int EspPlayerDeath_renderSd(const EspEndMissionIo* io,const EspPlayerDeathReport* report,
                            const uint32_t* crc,size_t count,uint16_t* strip,size_t capacity,
                            EspEndMissionResult* r){
    if(!deathValid(report)){resetResult(r);return fail(r,ESP_EM_TEXT,-1);}
    return renderSd(io,report->mapId==ESP_MAP_ID_INTRO?"player_death_background":
                    "player_death_four_actions",report,paintDeath,31,
                    crc,count,strip,capacity,r,NULL);
}
