#include "LUI_GlassMap.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

#define LUI_LCD_PIN_TO_MCU_SEG(pin)   (((pin) <= 8U) ? ((pin) + 3U) : ((pin) + 8U))
#define LUI_COM_TO_MASK(com) ((uint8_t)(1U << (8U - (com))))

static volatile uint8_t *LUI_Glass_GetMcuSegRegister(uint8_t mcu_seg)
{
    volatile uint8_t *base = (volatile uint8_t *)&SEG0;

    if (mcu_seg <= 25U)
    {
        return &base[mcu_seg];
    }
    else
    {
        /* Skip F041AH use-prohibited byte between SEG25 and SEG26. */
        return &base[mcu_seg + 1U];
    }
}

static const LUI_GlassSegmentMap_t s_glassMap[LCD_SEG_COUNT] =
{
    [LCD_SEG_INVALID] = { 0U, 0U, 0U, 0U, "INVALID" },
#define X(id, pin, com, name) \
    [id] = { (pin), (com), LUI_LCD_PIN_TO_MCU_SEG(pin), LUI_COM_TO_MASK(com), (name) },
    LUI_GLASS_SEGMENT_LIST
#undef X
};

static uint8_t LUI_Glass_IsValid(LUI_GlassSegmentId_t segment)
{
    return ((segment > LCD_SEG_INVALID) && (segment < LCD_SEG_COUNT)) ? 1U : 0U;
}

const LUI_GlassSegmentMap_t *LUI_Glass_GetMap(LUI_GlassSegmentId_t segment)
{
    if (LUI_Glass_IsValid(segment) == 0U)
    {
        return NULL;
    }

    return &s_glassMap[segment];
}

const char *LUI_Glass_GetName(LUI_GlassSegmentId_t segment)
{
    const LUI_GlassSegmentMap_t *map = LUI_Glass_GetMap(segment);

    if (map == NULL)
    {
        return "INVALID";
    }

    return map->name;
}

void LUI_Glass_Set(LUI_GlassSegmentId_t segment)
{
    const LUI_GlassSegmentMap_t *map;
    volatile uint8_t *reg;

    map = LUI_Glass_GetMap(segment);
    if (map == NULL)
    {
        return;
    }

    reg = LUI_Glass_GetMcuSegRegister(map->mcu_seg);
    *reg |= map->mask;
}

void LUI_Glass_Clear(LUI_GlassSegmentId_t segment)
{
    const LUI_GlassSegmentMap_t *map;
    volatile uint8_t *reg;

    map = LUI_Glass_GetMap(segment);
    if (map == NULL)
    {
        return;
    }

    reg = LUI_Glass_GetMcuSegRegister(map->mcu_seg);
    *reg &= (uint8_t)~map->mask;
}

void LUI_Glass_Write(LUI_GlassSegmentId_t segment, uint8_t on)
{
    if (on != 0U)
    {
        LUI_Glass_Set(segment);
    }
    else
    {
        LUI_Glass_Clear(segment);
    }
}

void LUI_Glass_ClearAllMapped(void)
{
    uint16_t i;

    for (i = 1U; i < (uint16_t)LCD_SEG_COUNT; i++)
    {
        LUI_Glass_Clear((LUI_GlassSegmentId_t)i);
    }
}

static void LUI_Glass_DebugDelay(uint32_t delay_count)
{
    while (delay_count-- != 0UL)
    {
        NOP();
    }
}

void LUI_Glass_DebugShow(LUI_GlassSegmentId_t segment)
{
    LUI_Glass_ClearAllMapped();
    LUI_Glass_Set(segment);
}

void LUI_Glass_DebugWalkAll(uint32_t delay_count)
{
    uint16_t i;

    for (i = 1U; i < (uint16_t)LCD_SEG_COUNT; i++)
    {
        LUI_Glass_DebugShow((LUI_GlassSegmentId_t)i);
        LUI_Glass_DebugDelay(delay_count);
    }

    LUI_Glass_ClearAllMapped();
}
