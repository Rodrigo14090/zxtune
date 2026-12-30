/* Standalone test: cc -std=c99 -Wall -Wextra -Werror pm64_tempo_test.c -o pm64_test */
#include "pm64_tempo.h"
#include <assert.h>
#include <stdlib.h>
static void put(uint8_t *ram, uint32_t pc, uint32_t w) {
    uint8_t *p=ram+(pc&0x1fffffffu);
    p[0]=(uint8_t)w; p[1]=(uint8_t)(w>>8); p[2]=(uint8_t)(w>>16); p[3]=(uint8_t)(w>>24);
}
int main(void) {
    uint8_t *ram=calloc(1,0x400000u); uint32_t pc=PM64_FRAME_START;
    assert(ram);
    assert(!pm64_has_signature(ram,0x400000u));
    put(ram,pc,pm64_jal(0x80053654u));
    put(ram,pc+4,pm64_jal(0x8004E4B8u));
    put(ram,pc+8,pm64_jal(0x8004E4B8u));
    put(ram,pc+12,0x8c820008u); put(ram,pc+16,0x8ca20008u);
    put(ram,pc+20,0xac820010u); put(ram,pc+24,0xaca20010u);
    assert(pm64_has_signature(ram,0x400000u));
    assert(!pm64_has_signature(ram,0x1000u));
    put(ram,pc+8,0); assert(!pm64_has_signature(ram,0x400000u));
    assert(pm64_scale_step(120000,200000,125)==150000);
    assert(pm64_scale_step(120000,200000,200)==200000);
    assert(pm64_scale_step(120000,200000,50)==60000);
    assert(pm64_scale_step(120000,200000,100)==120000);
    assert(pm64_scale_step(1,200000,200)==1);
    assert(pm64_scale_step(120000,1000,200)==120000);
    free(ram);
    return 0;
}
