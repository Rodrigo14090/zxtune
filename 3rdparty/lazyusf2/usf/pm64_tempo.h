/*
 * Experimental native sequencer tempo for the US Paper Mario audio engine.
 * Reference: https://github.com/pmret/papermario/blob/main/src/audio/core/engine.c
 * Symbol addresses: https://github.com/pmret/papermario/blob/main/ver/us/symbol_addrs.txt
 * No game code or assets are included.
 */
#ifndef LAZYUSF_PM64_TEMPO_H
#define LAZYUSF_PM64_TEMPO_H
#include <stdint.h>
#include <stddef.h>

#define PM64_FRAME_START 0x800533D0u
#define PM64_FRAME_END   0x80053654u
#define PM64_BGM_A       0x8009A664u
#define PM64_BGM_B       0x8009A5FCu
#define PM64_STEP        8u
#define PM64_INTERVAL    12u

static inline uint32_t pm64_le_word(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8)
        | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static inline uint32_t pm64_jal(uint32_t target)
{
    return 0x0C000000u | ((target >> 2) & 0x03FFFFFFu);
}

/* Accept only the known US scheduler, with two BGM update call sites,
 * the synthesizer-frame call and the expected counter load/store shapes.
 * A trimmed rip missing this signature is deliberately left untouched. */
static inline int pm64_has_signature(const uint8_t *ram, size_t bytes)
{
    uint32_t pc;
    unsigned bgm = 0, synth = 0, loads = 0, stores = 0;
    if (bytes < (PM64_BGM_A & 0x1FFFFFFFu) + 4u)
        return 0;
    for (pc = PM64_FRAME_START; pc < PM64_FRAME_END; pc += 4)
    {
        uint32_t w = pm64_le_word(ram + (pc & 0x1FFFFFFFu));
        if (w == pm64_jal(0x8004E4B8u)) ++bgm;
        if (w == pm64_jal(0x80053654u)) ++synth;
        if ((w >> 26) == 0x23u && (w & 0xFFFFu) == PM64_STEP) ++loads;
        if ((w >> 26) == 0x2Bu && (w & 0xFFFFu) == 0x10u) ++stores;
    }
    return bgm == 2 && synth >= 1 && loads >= 2 && stores >= 2;
}

/* The original scheduler handles at most one tick per audio frame. Never
 * exceed that limit; do not modify the special inactive step of 1. */
static inline int32_t pm64_scale_step(int32_t step, uint32_t interval, unsigned percent)
{
    uint64_t scaled;
    if (percent == 100 || percent < 50 || percent > 200 || step <= 1
        || interval < 80000u || interval > 500000u || (uint32_t)step > interval)
        return step;
    scaled = ((uint64_t)(uint32_t)step * percent + 50u) / 100u;
    return (int32_t)(scaled > interval ? interval : scaled);
}
#endif
