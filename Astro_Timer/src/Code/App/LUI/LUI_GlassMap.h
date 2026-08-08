#ifndef LUI_GLASSMAP_H
#define LUI_GLASSMAP_H

#include <stdint.h>
#include "iodefine.h"
#include "iodefine_ext.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Auto-generated LCD glass mapping for CX52887S.
 * Designator -> LCD pin + COM -> MCU SEG RAM + bit mask.
 *
 * MCU mapping from schematic:
 *   LCD pin 1..8   -> MCU SEG4..SEG11
 *   LCD pin 9..34  -> MCU SEG17..SEG42
 */

typedef enum
{
    LCD_SEG_INVALID = 0,
#define X(id, pin, com, name) id,
#define LUI_GLASS_SEGMENT_LIST \
    X(LCD_SEG_10A           ,  1U, 1U, "10A") \
    X(LCD_SEG_10F           ,  1U, 2U, "10F") \
    X(LCD_SEG_10E           ,  1U, 3U, "10E") \
    X(LCD_SEG_10D           ,  1U, 4U, "10D") \
    X(LCD_SEG_18A           ,  1U, 5U, "18A") \
    X(LCD_SEG_18F           ,  1U, 6U, "18F") \
    X(LCD_SEG_18E           ,  1U, 7U, "18E") \
    X(LCD_SEG_18D           ,  1U, 8U, "18D") \
    X(LCD_SEG_10B           ,  2U, 1U, "10B") \
    X(LCD_SEG_10G           ,  2U, 2U, "10G") \
    X(LCD_SEG_10C           ,  2U, 3U, "10C") \
    X(LCD_SEG_18B           ,  2U, 5U, "18B") \
    X(LCD_SEG_18G           ,  2U, 6U, "18G") \
    X(LCD_SEG_18C           ,  2U, 7U, "18C") \
    X(LCD_SEG_Y15           ,  2U, 8U, "Y15") \
    X(LCD_SEG_11A           ,  3U, 1U, "11A") \
    X(LCD_SEG_11F           ,  3U, 2U, "11F") \
    X(LCD_SEG_11E           ,  3U, 3U, "11E") \
    X(LCD_SEG_11D           ,  3U, 4U, "11D") \
    X(LCD_SEG_19A           ,  3U, 5U, "19A") \
    X(LCD_SEG_19F           ,  3U, 6U, "19F") \
    X(LCD_SEG_19E           ,  3U, 7U, "19E") \
    X(LCD_SEG_19D           ,  3U, 8U, "19D") \
    X(LCD_SEG_11B           ,  4U, 1U, "11B") \
    X(LCD_SEG_11G           ,  4U, 2U, "11G") \
    X(LCD_SEG_11C           ,  4U, 3U, "11C") \
    X(LCD_SEG_Y9            ,  4U, 4U, "Y9") \
    X(LCD_SEG_19B           ,  4U, 5U, "19B") \
    X(LCD_SEG_19G           ,  4U, 6U, "19G") \
    X(LCD_SEG_19C           ,  4U, 7U, "19C") \
    X(LCD_SEG_Y16           ,  4U, 8U, "Y16") \
    X(LCD_SEG_12A           ,  5U, 1U, "12A") \
    X(LCD_SEG_12F           ,  5U, 2U, "12F") \
    X(LCD_SEG_12E           ,  5U, 3U, "12E") \
    X(LCD_SEG_12D           ,  5U, 4U, "12D") \
    X(LCD_SEG_20A           ,  5U, 5U, "20A") \
    X(LCD_SEG_20F           ,  5U, 6U, "20F") \
    X(LCD_SEG_20E           ,  5U, 7U, "20E") \
    X(LCD_SEG_20D           ,  5U, 8U, "20D") \
    X(LCD_SEG_12B           ,  6U, 1U, "12B") \
    X(LCD_SEG_12G           ,  6U, 2U, "12G") \
    X(LCD_SEG_12C           ,  6U, 3U, "12C") \
    X(LCD_SEG_Y10           ,  6U, 4U, "Y10") \
    X(LCD_SEG_20B           ,  6U, 5U, "20B") \
    X(LCD_SEG_20G           ,  6U, 6U, "20G") \
    X(LCD_SEG_20C           ,  6U, 7U, "20C") \
    X(LCD_SEG_Y17           ,  6U, 8U, "Y17") \
    X(LCD_SEG_13A           ,  7U, 1U, "13A") \
    X(LCD_SEG_13F           ,  7U, 2U, "13F") \
    X(LCD_SEG_13E           ,  7U, 3U, "13E") \
    X(LCD_SEG_13D           ,  7U, 4U, "13D") \
    X(LCD_SEG_21A           ,  7U, 5U, "21A") \
    X(LCD_SEG_21F           ,  7U, 6U, "21F") \
    X(LCD_SEG_21E           ,  7U, 7U, "21E") \
    X(LCD_SEG_21D           ,  7U, 8U, "21D") \
    X(LCD_SEG_13B           ,  8U, 1U, "13B") \
    X(LCD_SEG_13G           ,  8U, 2U, "13G") \
    X(LCD_SEG_13C           ,  8U, 3U, "13C") \
    X(LCD_SEG_Y12           ,  8U, 4U, "Y12") \
    X(LCD_SEG_21B           ,  8U, 5U, "21B") \
    X(LCD_SEG_21G           ,  8U, 6U, "21G") \
    X(LCD_SEG_21C           ,  8U, 7U, "21C") \
    X(LCD_SEG_Y18           ,  8U, 8U, "Y18") \
    X(LCD_SEG_T1            ,  9U, 1U, "T1") \
    X(LCD_SEG_1D            ,  9U, 2U, "1D") \
    X(LCD_SEG_1E            ,  9U, 3U, "1E") \
    X(LCD_SEG_1N            ,  9U, 4U, "1N") \
    X(LCD_SEG_1G            ,  9U, 5U, "1G") \
    X(LCD_SEG_1F            ,  9U, 6U, "1F") \
    X(LCD_SEG_1I            ,  9U, 7U, "1I") \
    X(LCD_SEG_1A            ,  9U, 8U, "1A") \
    X(LCD_SEG_Y1            , 10U, 1U, "Y1") \
    X(LCD_SEG_1C            , 10U, 2U, "1C") \
    X(LCD_SEG_1L            , 10U, 3U, "1L") \
    X(LCD_SEG_1M            , 10U, 4U, "1M") \
    X(LCD_SEG_1H            , 10U, 5U, "1H") \
    X(LCD_SEG_1J            , 10U, 6U, "1J") \
    X(LCD_SEG_1K            , 10U, 7U, "1K") \
    X(LCD_SEG_1B            , 10U, 8U, "1B") \
    X(LCD_SEG_T2            , 11U, 1U, "T2") \
    X(LCD_SEG_2D            , 11U, 2U, "2D") \
    X(LCD_SEG_2E            , 11U, 3U, "2E") \
    X(LCD_SEG_2N            , 11U, 4U, "2N") \
    X(LCD_SEG_2G            , 11U, 5U, "2G") \
    X(LCD_SEG_2F            , 11U, 6U, "2F") \
    X(LCD_SEG_2I            , 11U, 7U, "2I") \
    X(LCD_SEG_2A            , 11U, 8U, "2A") \
    X(LCD_SEG_Y2            , 12U, 1U, "Y2") \
    X(LCD_SEG_2C            , 12U, 2U, "2C") \
    X(LCD_SEG_2L            , 12U, 3U, "2L") \
    X(LCD_SEG_2M            , 12U, 4U, "2M") \
    X(LCD_SEG_2H            , 12U, 5U, "2H") \
    X(LCD_SEG_2J            , 12U, 6U, "2J") \
    X(LCD_SEG_2K            , 12U, 7U, "2K") \
    X(LCD_SEG_2B            , 12U, 8U, "2B") \
    X(LCD_SEG_T3            , 13U, 1U, "T3") \
    X(LCD_SEG_3D            , 13U, 2U, "3D") \
    X(LCD_SEG_3E            , 13U, 3U, "3E") \
    X(LCD_SEG_3N            , 13U, 4U, "3N") \
    X(LCD_SEG_3G            , 13U, 5U, "3G") \
    X(LCD_SEG_3F            , 13U, 6U, "3F") \
    X(LCD_SEG_3I            , 13U, 7U, "3I") \
    X(LCD_SEG_3A            , 13U, 8U, "3A") \
    X(LCD_SEG_Y3            , 14U, 1U, "Y3") \
    X(LCD_SEG_3C            , 14U, 2U, "3C") \
    X(LCD_SEG_3L            , 14U, 3U, "3L") \
    X(LCD_SEG_3M            , 14U, 4U, "3M") \
    X(LCD_SEG_3H            , 14U, 5U, "3H") \
    X(LCD_SEG_3J            , 14U, 6U, "3J") \
    X(LCD_SEG_3K            , 14U, 7U, "3K") \
    X(LCD_SEG_3B            , 14U, 8U, "3B") \
    X(LCD_SEG_T4            , 15U, 1U, "T4") \
    X(LCD_SEG_4D            , 15U, 2U, "4D") \
    X(LCD_SEG_4E            , 15U, 3U, "4E") \
    X(LCD_SEG_4N            , 15U, 4U, "4N") \
    X(LCD_SEG_4G            , 15U, 5U, "4G") \
    X(LCD_SEG_4F            , 15U, 6U, "4F") \
    X(LCD_SEG_4I            , 15U, 7U, "4I") \
    X(LCD_SEG_4A            , 15U, 8U, "4A") \
    X(LCD_SEG_Y4            , 16U, 1U, "Y4") \
    X(LCD_SEG_4C            , 16U, 2U, "4C") \
    X(LCD_SEG_4L            , 16U, 3U, "4L") \
    X(LCD_SEG_4M            , 16U, 4U, "4M") \
    X(LCD_SEG_4H            , 16U, 5U, "4H") \
    X(LCD_SEG_4J            , 16U, 6U, "4J") \
    X(LCD_SEG_4K            , 16U, 7U, "4K") \
    X(LCD_SEG_4B            , 16U, 8U, "4B") \
    X(LCD_SEG_T5            , 17U, 1U, "T5") \
    X(LCD_SEG_5D            , 17U, 2U, "5D") \
    X(LCD_SEG_5E            , 17U, 3U, "5E") \
    X(LCD_SEG_5N            , 17U, 4U, "5N") \
    X(LCD_SEG_5G            , 17U, 5U, "5G") \
    X(LCD_SEG_5F            , 17U, 6U, "5F") \
    X(LCD_SEG_5I            , 17U, 7U, "5I") \
    X(LCD_SEG_5A            , 17U, 8U, "5A") \
    X(LCD_SEG_Y5            , 18U, 1U, "Y5") \
    X(LCD_SEG_5C            , 18U, 2U, "5C") \
    X(LCD_SEG_5L            , 18U, 3U, "5L") \
    X(LCD_SEG_5M            , 18U, 4U, "5M") \
    X(LCD_SEG_5H            , 18U, 5U, "5H") \
    X(LCD_SEG_5J            , 18U, 6U, "5J") \
    X(LCD_SEG_5K            , 18U, 7U, "5K") \
    X(LCD_SEG_5B            , 18U, 8U, "5B") \
    X(LCD_SEG_T6            , 19U, 1U, "T6") \
    X(LCD_SEG_6D            , 19U, 2U, "6D") \
    X(LCD_SEG_6E            , 19U, 3U, "6E") \
    X(LCD_SEG_6N            , 19U, 4U, "6N") \
    X(LCD_SEG_6G            , 19U, 5U, "6G") \
    X(LCD_SEG_6F            , 19U, 6U, "6F") \
    X(LCD_SEG_6I            , 19U, 7U, "6I") \
    X(LCD_SEG_6A            , 19U, 8U, "6A") \
    X(LCD_SEG_Y6            , 20U, 1U, "Y6") \
    X(LCD_SEG_6C            , 20U, 2U, "6C") \
    X(LCD_SEG_6L            , 20U, 3U, "6L") \
    X(LCD_SEG_6M            , 20U, 4U, "6M") \
    X(LCD_SEG_6H            , 20U, 5U, "6H") \
    X(LCD_SEG_6J            , 20U, 6U, "6J") \
    X(LCD_SEG_6K            , 20U, 7U, "6K") \
    X(LCD_SEG_6B            , 20U, 8U, "6B") \
    X(LCD_SEG_T7            , 21U, 1U, "T7") \
    X(LCD_SEG_7D            , 21U, 2U, "7D") \
    X(LCD_SEG_7E            , 21U, 3U, "7E") \
    X(LCD_SEG_7N            , 21U, 4U, "7N") \
    X(LCD_SEG_7G            , 21U, 5U, "7G") \
    X(LCD_SEG_7F            , 21U, 6U, "7F") \
    X(LCD_SEG_7I            , 21U, 7U, "7I") \
    X(LCD_SEG_7A            , 21U, 8U, "7A") \
    X(LCD_SEG_Y7            , 22U, 1U, "Y7") \
    X(LCD_SEG_7C            , 22U, 2U, "7C") \
    X(LCD_SEG_7L            , 22U, 3U, "7L") \
    X(LCD_SEG_7M            , 22U, 4U, "7M") \
    X(LCD_SEG_7H            , 22U, 5U, "7H") \
    X(LCD_SEG_7J            , 22U, 6U, "7J") \
    X(LCD_SEG_7K            , 22U, 7U, "7K") \
    X(LCD_SEG_7B            , 22U, 8U, "7B") \
    X(LCD_SEG_T8            , 23U, 1U, "T8") \
    X(LCD_SEG_8D            , 23U, 2U, "8D") \
    X(LCD_SEG_8E            , 23U, 3U, "8E") \
    X(LCD_SEG_8N            , 23U, 4U, "8N") \
    X(LCD_SEG_8G            , 23U, 5U, "8G") \
    X(LCD_SEG_8F            , 23U, 6U, "8F") \
    X(LCD_SEG_8I            , 23U, 7U, "8I") \
    X(LCD_SEG_8A            , 23U, 8U, "8A") \
    X(LCD_SEG_Y8            , 24U, 1U, "Y8") \
    X(LCD_SEG_8C            , 24U, 2U, "8C") \
    X(LCD_SEG_8L            , 24U, 3U, "8L") \
    X(LCD_SEG_8M            , 24U, 4U, "8M") \
    X(LCD_SEG_8H            , 24U, 5U, "8H") \
    X(LCD_SEG_8J            , 24U, 6U, "8J") \
    X(LCD_SEG_8K            , 24U, 7U, "8K") \
    X(LCD_SEG_8B            , 24U, 8U, "8B") \
    X(LCD_SEG_T9            , 25U, 1U, "T9") \
    X(LCD_SEG_9D            , 25U, 2U, "9D") \
    X(LCD_SEG_9E            , 25U, 3U, "9E") \
    X(LCD_SEG_9N            , 25U, 4U, "9N") \
    X(LCD_SEG_9G            , 25U, 5U, "9G") \
    X(LCD_SEG_9F            , 25U, 6U, "9F") \
    X(LCD_SEG_9I            , 25U, 7U, "9I") \
    X(LCD_SEG_9A            , 25U, 8U, "9A") \
    X(LCD_SEG_9C            , 26U, 2U, "9C") \
    X(LCD_SEG_9L            , 26U, 3U, "9L") \
    X(LCD_SEG_9M            , 26U, 4U, "9M") \
    X(LCD_SEG_9H            , 26U, 5U, "9H") \
    X(LCD_SEG_9J            , 26U, 6U, "9J") \
    X(LCD_SEG_9K            , 26U, 7U, "9K") \
    X(LCD_SEG_9B            , 26U, 8U, "9B") \
    X(LCD_SEG_15B           , 27U, 4U, "15B") \
    X(LCD_SEG_T26           , 27U, 5U, "T26") \
    X(LCD_SEG_15G           , 27U, 6U, "15G") \
    X(LCD_SEG_15C           , 27U, 7U, "15C") \
    X(LCD_SEG_T11           , 28U, 1U, "T11") \
    X(LCD_SEG_T10           , 28U, 2U, "T10") \
    X(LCD_SEG_T13           , 28U, 3U, "T13") \
    X(LCD_SEG_T12           , 28U, 4U, "T12") \
    X(LCD_SEG_15A           , 28U, 5U, "15A") \
    X(LCD_SEG_15F           , 28U, 6U, "15F") \
    X(LCD_SEG_15E           , 28U, 7U, "15E") \
    X(LCD_SEG_15D           , 28U, 8U, "15D") \
    X(LCD_SEG_14B           , 29U, 1U, "14B") \
    X(LCD_SEG_14G           , 29U, 2U, "14G") \
    X(LCD_SEG_14C           , 29U, 3U, "14C") \
    X(LCD_SEG_Y11           , 29U, 4U, "Y11") \
    X(LCD_SEG_22B           , 29U, 5U, "22B") \
    X(LCD_SEG_22G           , 29U, 6U, "22G") \
    X(LCD_SEG_22C           , 29U, 7U, "22C") \
    X(LCD_SEG_14A           , 30U, 1U, "14A") \
    X(LCD_SEG_14F           , 30U, 2U, "14F") \
    X(LCD_SEG_14E           , 30U, 3U, "14E") \
    X(LCD_SEG_14D           , 30U, 4U, "14D") \
    X(LCD_SEG_22A           , 30U, 5U, "22A") \
    X(LCD_SEG_22F           , 30U, 6U, "22F") \
    X(LCD_SEG_22E           , 30U, 7U, "22E") \
    X(LCD_SEG_22D           , 30U, 8U, "22D") \
    X(LCD_SEG_17B           , 31U, 1U, "17B") \
    X(LCD_SEG_17G           , 31U, 2U, "17G") \
    X(LCD_SEG_17C           , 31U, 3U, "17C") \
    X(LCD_SEG_Y14           , 31U, 4U, "Y14") \
    X(LCD_SEG_T27           , 31U, 5U, "T27") \
    X(LCD_SEG_T28           , 31U, 6U, "T28") \
    X(LCD_SEG_T29           , 31U, 7U, "T29") \
    X(LCD_SEG_T30           , 31U, 8U, "T30") \
    X(LCD_SEG_17A           , 32U, 1U, "17A") \
    X(LCD_SEG_17F           , 32U, 2U, "17F") \
    X(LCD_SEG_17E           , 32U, 3U, "17E") \
    X(LCD_SEG_17D           , 32U, 4U, "17D") \
    X(LCD_SEG_T22           , 32U, 5U, "T22") \
    X(LCD_SEG_T23           , 32U, 6U, "T23") \
    X(LCD_SEG_T24           , 32U, 7U, "T24") \
    X(LCD_SEG_T25           , 32U, 8U, "T25") \
    X(LCD_SEG_16B           , 33U, 1U, "16B") \
    X(LCD_SEG_16G           , 33U, 2U, "16G") \
    X(LCD_SEG_16C           , 33U, 3U, "16C") \
    X(LCD_SEG_Y13           , 33U, 4U, "Y13") \
    X(LCD_SEG_T20           , 33U, 5U, "T20") \
    X(LCD_SEG_T18           , 33U, 6U, "T18") \
    X(LCD_SEG_T19           , 33U, 7U, "T19") \
    X(LCD_SEG_T21           , 33U, 8U, "T21") \
    X(LCD_SEG_16A           , 34U, 1U, "16A") \
    X(LCD_SEG_16F           , 34U, 2U, "16F") \
    X(LCD_SEG_16E           , 34U, 3U, "16E") \
    X(LCD_SEG_16D           , 34U, 4U, "16D") \
    X(LCD_SEG_T14           , 34U, 5U, "T14") \
    X(LCD_SEG_T15           , 34U, 6U, "T15") \
    X(LCD_SEG_T16           , 34U, 7U, "T16") \
    X(LCD_SEG_T17           , 34U, 8U, "T17")

    LUI_GLASS_SEGMENT_LIST
#undef X
    LCD_SEG_COUNT
} LUI_GlassSegmentId_t;

typedef struct
{
    uint8_t lcd_pin;       /* LCD physical pin, 1..34 */
    uint8_t com;           /* LCD COM number, 1..8 */
    uint8_t mcu_seg;       /* RL78 LCD SEG number */
    uint8_t mask;          /* COM bit mask */
    const char *name;      /* Datasheet designator */
} LUI_GlassSegmentMap_t;

void LUI_Glass_Set(LUI_GlassSegmentId_t segment);
void LUI_Glass_Clear(LUI_GlassSegmentId_t segment);
void LUI_Glass_Write(LUI_GlassSegmentId_t segment, uint8_t on);
void LUI_Glass_ClearAllMapped(void);

const LUI_GlassSegmentMap_t *LUI_Glass_GetMap(LUI_GlassSegmentId_t segment);
const char *LUI_Glass_GetName(LUI_GlassSegmentId_t segment);

/* Debug helpers */
void LUI_Glass_DebugShow(LUI_GlassSegmentId_t segment);
void LUI_Glass_DebugWalkAll(uint32_t delay_count);

#ifdef __cplusplus
}
#endif

#endif /* LUI_GLASSMAP_H */
