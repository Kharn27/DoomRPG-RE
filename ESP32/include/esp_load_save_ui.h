#ifndef ESP_LOAD_SAVE_UI_H
#define ESP_LOAD_SAVE_UI_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum { ESP_LOAD_SAVE_SLOTS=10, ESP_LOAD_SAVE_ROWS=4, ESP_LOAD_SAVE_PAGES=3 };
enum { ESP_LOAD_SAVE_EMPTY=0, ESP_LOAD_SAVE_HEADER=1, ESP_LOAD_SAVE_UNKNOWN=2 };
typedef struct {
    char map[12];
    uint32_t credits;
    uint8_t slot, status, level, hp, maxHp, armor, maxArmor;
} EspLoadSaveRow;
typedef struct {
    EspLoadSaveRow rows[ESP_LOAD_SAVE_ROWS];
    uint8_t page, focus, loadEnabled, rejected;
} EspLoadSaveReport;
enum { ESP_LOAD_SAVE_MISS=0, ESP_LOAD_SAVE_PREV=5, ESP_LOAD_SAVE_LOAD=6,
       ESP_LOAD_SAVE_BACK=7, ESP_LOAD_SAVE_NEXT=8 };
/* Row hits 1..4. Coordinates are physical LCD pixels, half-open. */
static inline int EspLoadSave_hit(int x,int y) {
    if(x>=8 && x<193 && y>=58 && y<198) return 1+(y-58)/35;
    if(y<201 || y>=229) return ESP_LOAD_SAVE_MISS;
    if(x>=8 && x<55) return ESP_LOAD_SAVE_PREV;
    if(x>=58 && x<164) return ESP_LOAD_SAVE_LOAD;
    if(x>=166 && x<264) return ESP_LOAD_SAVE_BACK;
    if(x>=265 && x<312) return ESP_LOAD_SAVE_NEXT;
    return ESP_LOAD_SAVE_MISS;
}
static inline unsigned EspLoadSave_page(unsigned slot) {
    return (slot-1U)/ESP_LOAD_SAVE_ROWS;
}
int EspLoadSave_present(const EspLoadSaveReport*);
#ifdef __cplusplus
}
class TFT_eSPI;
int EspLoadSave_draw(TFT_eSPI*,const EspLoadSaveReport*);
#endif
#endif
