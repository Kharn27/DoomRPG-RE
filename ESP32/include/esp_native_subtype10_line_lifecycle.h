#ifndef ESP_NATIVE_SUBTYPE10_LINE_LIFECYCLE_H
#define ESP_NATIVE_SUBTYPE10_LINE_LIFECYCLE_H
#include <stdint.h>

/* Value-only transition leaf. No persistent owner, no production caller.
 * OPEN and LINKED are independent; original load links source-open lines.
 * Original CLOSE on an already-linked entity blindly prepends it again:
 * reject that unsafe topology rather than emulate a cyclic entityDb.
 * REMOVE means only the unlink consequence AFTER the original tile script;
 * the caller must qualify the script separately before using this leaf. */
enum {
    ESP_SUBTYPE10_LINE_EXISTS=1U,
    ESP_SUBTYPE10_LINE_LINKED=2U,
    ESP_SUBTYPE10_LINE_OPEN=4U,
    ESP_SUBTYPE10_LINE_LOCKED=8U
};
enum {
    ESP_SUBTYPE10_LINE_MOVE=6,
    ESP_SUBTYPE10_LINE_CMD_OPEN=15,
    ESP_SUBTYPE10_LINE_CMD_CLOSE=16,
    ESP_SUBTYPE10_LINE_CMD_LOCK=100,
    ESP_SUBTYPE10_LINE_CMD_UNLOCK=101,
    ESP_SUBTYPE10_LINE_CMD_REMOVE=102
};
enum {
    ESP_SUBTYPE10_LINE_INVALID=-1,
    ESP_SUBTYPE10_LINE_NOOP=0,
    ESP_SUBTYPE10_LINE_APPLIED=1
};
typedef struct {
    uint16_t texture;
    uint8_t type,subtype,bits,reserved;
} EspNativeSubtype10LineLife;

static inline int EspNativeSubtype10LineLife_step(
    const EspNativeSubtype10LineLife* before,uint32_t sourceFlags,
    unsigned command,unsigned eventFlags,unsigned force,
    EspNativeSubtype10LineLife* after) {
    if (!before||!after||before->reserved||before->bits>15U||force>1U||
        ((before->bits&ESP_SUBTYPE10_LINE_LINKED)&&
         !(before->bits&ESP_SUBTYPE10_LINE_EXISTS))||
        ((before->bits&ESP_SUBTYPE10_LINE_EXISTS)?
            before->type>=32U:before->type!=UINT8_MAX||before->subtype!=UINT8_MAX))
        return ESP_SUBTYPE10_LINE_INVALID;
    EspNativeSubtype10LineLife next=*before;
    unsigned exists=!!(next.bits&ESP_SUBTYPE10_LINE_EXISTS);
    unsigned linked=!!(next.bits&ESP_SUBTYPE10_LINE_LINKED);
    unsigned open=!!(next.bits&ESP_SUBTYPE10_LINE_OPEN);
    unsigned locked=!!(next.bits&ESP_SUBTYPE10_LINE_LOCKED);
    switch(command) {
    case ESP_SUBTYPE10_LINE_MOVE:
    case ESP_SUBTYPE10_LINE_CMD_OPEN:
    case ESP_SUBTYPE10_LINE_CMD_CLOSE:
        if (force) return ESP_SUBTYPE10_LINE_INVALID;
        if (locked||(command==ESP_SUBTYPE10_LINE_CMD_OPEN&&open)||
            (command==ESP_SUBTYPE10_LINE_CMD_CLOSE&&!open)||
            (command==ESP_SUBTYPE10_LINE_MOVE&&open&&!(sourceFlags&24U)&&eventFlags==1280U)) {
            *after=next;
            return ESP_SUBTYPE10_LINE_NOOP;
        }
        if (open) {
            if (exists&&linked) return ESP_SUBTYPE10_LINE_INVALID;
            next.bits&=(uint8_t)~ESP_SUBTYPE10_LINE_OPEN;
            if (exists) next.bits|=ESP_SUBTYPE10_LINE_LINKED;
        } else {
            next.bits|=ESP_SUBTYPE10_LINE_OPEN;
            next.bits&=(uint8_t)~ESP_SUBTYPE10_LINE_LINKED;
        }
        break;
    case ESP_SUBTYPE10_LINE_CMD_LOCK:
        next.bits|=ESP_SUBTYPE10_LINE_LOCKED;
        if (force||next.texture==10U) {
            next.texture=9U;
            if (exists) {next.type=0;next.subtype=1;}
        }
        break;
    case ESP_SUBTYPE10_LINE_CMD_UNLOCK:
        next.bits&=(uint8_t)~ESP_SUBTYPE10_LINE_LOCKED;
        if (force||next.texture==9U) {
            next.texture=10U;
            if (exists) {next.type=0;next.subtype=2;}
        }
        break;
    case ESP_SUBTYPE10_LINE_CMD_REMOVE:
        if (!exists||force) return ESP_SUBTYPE10_LINE_INVALID;
        next.bits&=(uint8_t)~ESP_SUBTYPE10_LINE_LINKED;
        break;
    default:return ESP_SUBTYPE10_LINE_INVALID;
    }
    *after=next;
    return ESP_SUBTYPE10_LINE_APPLIED;
}
#endif
