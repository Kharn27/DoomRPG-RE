#ifndef ESP_LOAD_SAVE_UI_H
#define ESP_LOAD_SAVE_UI_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum {
    ESP_LOAD_SAVE_SLOTS=20, ESP_LOAD_SAVE_ROWS=3,
    ESP_LOAD_SAVE_PAGES=(ESP_LOAD_SAVE_SLOTS+ESP_LOAD_SAVE_ROWS-1)/ESP_LOAD_SAVE_ROWS,
    ESP_LOAD_SAVE_CLASSIC_ROWS=5,
    ESP_LOAD_SAVE_CLASSIC_PAGES=(ESP_LOAD_SAVE_SLOTS+ESP_LOAD_SAVE_CLASSIC_ROWS-1)/ESP_LOAD_SAVE_CLASSIC_ROWS
};
enum { ESP_LOAD_SAVE_ROW_TOP=58, ESP_LOAD_SAVE_ROW_H=44, ESP_LOAD_SAVE_ROW_PITCH=46 };
enum { ESP_LOAD_SAVE_EMPTY=0, ESP_LOAD_SAVE_HEADER=1, ESP_LOAD_SAVE_UNKNOWN=2 };
enum { ESP_LOAD_SAVE_TIME_UNKNOWN=0, ESP_LOAD_SAVE_TIME_COMPLETE=1,
       ESP_LOAD_SAVE_TIME_PARTIAL=2 };
typedef struct {
    char map[12];
    uint32_t credits, elapsedMs;
    uint8_t slot, status, level, hp, maxHp, armor, maxArmor, elapsedStatus;
} EspLoadSaveRow;
typedef struct {
    EspLoadSaveRow rows[ESP_LOAD_SAVE_ROWS];
    uint8_t page, focus, loadEnabled, rejected;
    uint8_t armed, bright, saving, pulseOnly;
    uint8_t selected; /* explicit slot selection, independent of page cursor */
} EspLoadSaveReport;
enum { ESP_LOAD_SAVE_MISS=0, ESP_LOAD_SAVE_PREV=5,
       ESP_LOAD_SAVE_BACK=7, ESP_LOAD_SAVE_NEXT=8 };
/* Row hits 1..3. Two-pixel gutters are never actionable. */
static inline int EspLoadSave_hit(int x,int y) {
    if(x>=8 && x<193 && y>=ESP_LOAD_SAVE_ROW_TOP &&
       y<ESP_LOAD_SAVE_ROW_TOP+ESP_LOAD_SAVE_ROWS*ESP_LOAD_SAVE_ROW_PITCH){
        const int rel=y-ESP_LOAD_SAVE_ROW_TOP;
        if(rel%ESP_LOAD_SAVE_ROW_PITCH<ESP_LOAD_SAVE_ROW_H)return 1+rel/ESP_LOAD_SAVE_ROW_PITCH;
    }
    if(y<201 || y>=229) return ESP_LOAD_SAVE_MISS;
    if(x>=8 && x<88) return ESP_LOAD_SAVE_PREV;
    if(x>=92 && x<228) return ESP_LOAD_SAVE_BACK;
    if(x>=232 && x<312) return ESP_LOAD_SAVE_NEXT;
    return ESP_LOAD_SAVE_MISS;
}
static inline unsigned EspLoadSave_page(unsigned slot) {
    return (slot-1U)/ESP_LOAD_SAVE_ROWS;
}
static inline unsigned EspLoadSave_classicPage(unsigned slot) {
    return (slot-1U)/ESP_LOAD_SAVE_CLASSIC_ROWS;
}
static inline unsigned EspLoadSave_classicFirst(unsigned page) {
    return 1U+page*ESP_LOAD_SAVE_CLASSIC_ROWS;
}
/* Read-only overlay lease; caller owns exact selector lifetime. */
void EspLoadSave_begin(void);
void EspLoadSave_release(void);
int EspLoadSave_present(const EspLoadSaveReport*);
#ifdef __cplusplus
}
class TFT_eSPI;
int EspLoadSave_draw(TFT_eSPI*,const EspLoadSaveReport*);
#endif
#endif
