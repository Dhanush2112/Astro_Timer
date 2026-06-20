# LUI Module Design Document

**Location:** `Code/App/LUI/`  
**Files:** `LUI.h`, `LUI.c`  
**Depends on:** `HAL_LCD`, `DateTime`, `CfgDataStore`, `Scheduler`

---

## Purpose

LUI (Local User Interface) owns all user-visible output on the device LCD and all key-input
processing. It sits between the application modules (DateTime, CfgDataStore, Scheduler) and the
hardware abstraction layer (HAL_LCD, HAL_GPIO), converting application state into segment drive
commands and translating button presses into configuration writes.

This document covers the first deliverable: the **home screen** — the default view shown when no
menu is active.

---

## Display Hardware

The device uses a custom **segmented LCD** driven directly by RL78/L13 port pins using a
multiplexed COM/SEG scheme. There is no external LCD controller IC; the MCU drives the COM lines
with a periodic waveform and updates the SEG lines each COM period.

Hardware details (to be confirmed at schematic review):

| Property         | Value (expected)           |
|------------------|----------------------------|
| Drive scheme     | Mux (COM × SEG lines)      |
| COM lines        | TBD — typically 4          |
| SEG lines        | TBD — MCU port pins        |
| Refresh rate     | ≥ 50 Hz (timer ISR driven) |
| Glass type       | Custom; segment positions fixed |

The `HAL_LCD` module owns all COM/SEG pin configuration, the refresh timer, and the segment RAM
buffer. All other modules interact with the display only through `HAL_LCD_SetSegment()` and
`HAL_LCD_SetTimeDigit()`.

---

## Home Screen Layout

The home screen maps directly to the physical segment positions on the LCD glass. Numbered
annotations refer to the hardware reference image.

```
┌─────────────────────────────────────────────────────┐
│  [1][2][3][4][5][6][7]    [Auto][Rnd][Hol][Man] (17)│  ← (9) Day of week
│                                                     │
│  [1] [ON/OFF] [☀][☽] [▪▪▪▪▪▪▪]        [☀/☽] (18) │  ← (10) Channel 1 + (19) Programs
│  [2] [ON/OFF] [☀][☽] [▪▪▪▪▪▪▪]                    │  ← (11) Channel 2 + (19) Programs
│                                                     │
│  [📅]  (date / setting-menu icon row)               │  ← (12) Date / setting menu
│                                                     │
│         ██:██   (large 7-seg HH:MM)                 │  ← (13) Time display
└─────────────────────────────────────────────────────┘
```

### Element Descriptions

| Ref | Name                       | Segments used                                      |
|-----|----------------------------|----------------------------------------------------|
| 9   | Day of week                | `LCD_SEG_DOW_1` … `LCD_SEG_DOW_7` (Mon=1, Sun=7)  |
| 10  | Channel 1 indication       | `LCD_SEG_CH1_ON/OFF`, `LCD_SEG_CH1_ASTRO`, `LCD_SEG_CH1_PROG` |
| 11  | Channel 2 indication       | `LCD_SEG_CH2_ON/OFF`, `LCD_SEG_CH2_ASTRO`, `LCD_SEG_CH2_PROG` |
| 12  | Date / setting menu        | `LCD_SEG_CALENDAR`                                 |
| 13  | Time display               | 4 × 7-segment digit positions + `LCD_SEG_TIME_COLON` |
| 17  | Operating mode             | `LCD_SEG_MODE_AUTO`, `LCD_SEG_MODE_RANDOM`, `LCD_SEG_MODE_HOLIDAY`, `LCD_SEG_MODE_MANUAL` |
| 18  | 12/24 h + astro direction  | `LCD_SEG_FMT_24H`, `LCD_SEG_ASTRO_RISE`, `LCD_SEG_ASTRO_SET` |
| 19  | Switch program indication  | `LCD_SEG_CH1_WEEK_1…7`, `LCD_SEG_CH2_WEEK_1…7`    |

---

## Segment Groups

### 9 — Day of Week

Seven segments, one per weekday. Only the segment matching the current day is lit.

| Segment             | Day       |
|---------------------|-----------|
| `LCD_SEG_DOW_1`     | Monday    |
| `LCD_SEG_DOW_2`     | Tuesday   |
| `LCD_SEG_DOW_3`     | Wednesday |
| `LCD_SEG_DOW_4`     | Thursday  |
| `LCD_SEG_DOW_5`     | Friday    |
| `LCD_SEG_DOW_6`     | Saturday  |
| `LCD_SEG_DOW_7`     | Sunday    |

### 10 / 11 — Channel State

Per-channel fixed-label segments showing relay output state and active switching modes.

| Segment               | Meaning                                         |
|-----------------------|-------------------------------------------------|
| `LCD_SEG_CH1_ON`      | Channel 1 relay is currently ON                 |
| `LCD_SEG_CH1_OFF`     | Channel 1 relay is currently OFF                |
| `LCD_SEG_CH1_ASTRO`   | Astronomical switching is enabled for channel 1 |
| `LCD_SEG_CH1_PROG`    | At least one time program is active for ch 1   |
| `LCD_SEG_CH2_ON`      | Channel 2 relay is currently ON                 |
| `LCD_SEG_CH2_OFF`     | Channel 2 relay is currently OFF                |
| `LCD_SEG_CH2_ASTRO`   | Astronomical switching is enabled for channel 2 |
| `LCD_SEG_CH2_PROG`    | At least one time program is active for ch 2   |

`ON` and `OFF` are mutually exclusive. Both `ASTRO` and `PROG` may be lit simultaneously if both
switching modes are active on the same channel.

### 12 — Date / Setting Menu

| Segment              | Meaning                                              |
|----------------------|------------------------------------------------------|
| `LCD_SEG_CALENDAR`   | Calendar / date icon — lit when in date-display or settings-menu context |

### 13 — Time Display

Four seven-segment digit positions and a colon segment.

| Identifier               | Position          |
|--------------------------|-------------------|
| `LCD_DIGIT_HOUR_TENS`    | Leftmost digit    |
| `LCD_DIGIT_HOUR_UNITS`   | Second digit      |
| `LCD_DIGIT_MIN_TENS`     | Third digit       |
| `LCD_DIGIT_MIN_UNITS`    | Rightmost digit   |
| `LCD_SEG_TIME_COLON`     | `:` between HH/MM |

The colon blinks once per second (500 ms on / 500 ms off) when the clock is running normally.
`HAL_LCD_SetTimeDigit()` accepts values `0`–`9`. A value of `LCD_DIGIT_BLANK` suppresses all
segments for that position (used to suppress a leading zero on the tens-of-hours digit in 12 h
format when the hour is 1–9).

### 17 — Operating Modes

Exactly one mode segment is lit at all times.

| Segment                   | Operating mode                  |
|---------------------------|---------------------------------|
| `LCD_SEG_MODE_AUTO`       | `MODE_AUTO` — automatic         |
| `LCD_SEG_MODE_RANDOM`     | `MODE_RANDOM` — random          |
| `LCD_SEG_MODE_HOLIDAY`    | `MODE_HOLIDAY` — holiday block  |
| `LCD_SEG_MODE_MANUAL`     | `MODE_MANUAL` — manual override |

### 18 — 12/24 h Format and Astronomical Direction

| Segment                | Meaning                                                |
|------------------------|--------------------------------------------------------|
| `LCD_SEG_FMT_24H`      | Lit when 24 h format is selected; absent = 12 h       |
| `LCD_SEG_ASTRO_RISE`   | Sunrise icon — lit when at least one channel uses `CHANNEL_MODE_SUNRISE_ON` |
| `LCD_SEG_ASTRO_SET`    | Sunset icon — lit when at least one channel uses `CHANNEL_MODE_SUNSET_ON`   |

### 19 — Switch Program Weekday Indicators

Seven small segments per channel, one per weekday. A segment is lit when the channel has at
least one **daily program** assigned to that weekday. Yearly programs do not contribute to this
display.

| Segment                 | Weekday   |
|-------------------------|-----------|
| `LCD_SEG_CH1_WEEK_1`    | Monday    |
| …                       | …         |
| `LCD_SEG_CH1_WEEK_7`    | Sunday    |
| `LCD_SEG_CH2_WEEK_1`    | Monday    |
| …                       | …         |
| `LCD_SEG_CH2_WEEK_7`    | Sunday    |

---

## Layered Architecture

```
┌──────────────────────────────────────────────────────────┐
│                       LUI Module                         │
│                                                          │
│  Collects:  DateTime_Get(), ParameterBlock_GetBlock(),   │
│             Scheduler_GetChannelState() (TBD)            │
│                                                          │
│  Produces:  HomeScreenData_t                             │
│  Renders:   LUI_HomeScreen_Render(HomeScreenData_t*)     │
└──────────────────────────┬───────────────────────────────┘
                           │ calls HAL_LCD_SetSegment()
                           │       HAL_LCD_SetTimeDigit()
                           │       HAL_LCD_Update()
┌──────────────────────────▼───────────────────────────────┐
│                     HAL_LCD Module                       │
│                                                          │
│  Owns:  segment RAM buffer, COM/SEG pin configuration,   │
│         mux refresh timer ISR                            │
│                                                          │
│  HAL_LCD_Init()                                          │
│  HAL_LCD_SetSegment(LcdSegment_t, bool)                  │
│  HAL_LCD_SetTimeDigit(LcdTimeDigitPos_t, uint8_t)        │
│  HAL_LCD_Update()   — copy buffer to shadow, arm ISR     │
└──────────────────────────┬───────────────────────────────┘
                           │ drives port pins
┌──────────────────────────▼───────────────────────────────┐
│  RL78/L13 PORT registers — COM0–COMn, SEG0–SEGm lines   │
│  LCD glass (custom segment layout, TBD at schematic)    │
└──────────────────────────────────────────────────────────┘
```

---

## HAL_LCD API Reference

**Location:** `Code/HAL/RL78_L13/HAL_LCD/`

### `void HAL_LCD_Init(void)`

Configures COM and SEG port pins as outputs, clears the segment buffer, and starts the mux
refresh timer. Must be called once before any other HAL_LCD function.

### `void HAL_LCD_SetSegment(LcdSegment_t segment, bool on)`

Sets a single named segment on or off in the RAM buffer. Does not immediately alter the LCD
glass; the change becomes visible at the next `HAL_LCD_Update()` call (or the next mux ISR cycle
if double-buffering is not used).

| Parameter  | Description                     |
|------------|---------------------------------|
| `segment`  | Named segment from `LcdSegment_t` |
| `on`       | `true` = segment lit            |

### `void HAL_LCD_SetTimeDigit(LcdTimeDigitPos_t pos, uint8_t value)`

Encodes a decimal digit (0–9) into the seven sub-segments of one time digit position. Pass
`LCD_DIGIT_BLANK` (0xFF) to extinguish all sub-segments for that position.

| Parameter | Description                                |
|-----------|--------------------------------------------|
| `pos`     | Digit position (`LCD_DIGIT_HOUR_TENS` etc) |
| `value`   | Decimal digit 0–9, or `LCD_DIGIT_BLANK`    |

### `void HAL_LCD_Update(void)`

Commits the current segment buffer so that the mux ISR will output it on the next COM cycle.
Call once after a complete set of `SetSegment` / `SetTimeDigit` calls to make all changes
appear simultaneously (tear-free update).

---

## LUI HomeScreen API Reference

### `HomeScreenData_t`

Snapshot of all application state needed to render one frame of the home screen.

```c
typedef struct
{
    /* Item 13 — Time */
    uint8_t          hour;              /* 0–23 (always 24 h internally)        */
    uint8_t          minute;            /* 0–59                                 */
    bool             colon_on;          /* false during the OFF half of blink   */
    bool             fmt_24h;           /* true = 24 h display, false = 12 h    */

    /* Item 9 — Day of week */
    uint8_t          day_of_week;       /* 1 = Monday … 7 = Sunday              */

    /* Item 17 — Operating mode */
    OperatingMode_t  mode;

    /* Item 10/11 — Channel output state */
    bool             ch1_output_on;     /* current relay state                  */
    bool             ch2_output_on;

    /* Item 10/11 — Channel switching configuration (from CfgDataStore) */
    ChannelMode_t    ch1_astro_mode;    /* DISABLED / SUNSET_ON / SUNRISE_ON    */
    ChannelMode_t    ch2_astro_mode;

    /* Item 19 — Weekday program masks (bit 0 = Monday, bit 6 = Sunday)         */
    /*           Set bit = channel has ≥1 daily program on that weekday         */
    uint8_t          ch1_week_mask;
    uint8_t          ch2_week_mask;

    /* Item 10/11 — Whether any time program is currently scheduled today */
    bool             ch1_prog_active;
    bool             ch2_prog_active;

    /* Item 12 — Calendar / menu context */
    bool             calendar_icon;

    /* Item 18 — Time format indicator already encoded in fmt_24h above.        */
    /*           Astro direction icons derived from ch*_astro_mode.             */
} HomeScreenData_t;
```

### `void LUI_HomeScreen_Render(HomeScreenData_t const *pData)`

Translates a `HomeScreenData_t` snapshot into a complete set of HAL_LCD calls, then calls
`HAL_LCD_Update()`. The caller is responsible for populating `pData` from the current
application state before calling this function.

Rendering rules applied internally:

| Rule | Detail |
|------|--------|
| Time hour in 12 h mode | Hours 13–23 mapped to 1–11; hours 0 and 12 both display as 12 |
| Leading zero suppression | `LCD_DIGIT_BLANK` used for `LCD_DIGIT_HOUR_TENS` when the tens digit is 0 in 12 h mode |
| Mode segments | All four mode segments written on every call; exactly one is set `true` |
| Channel ON/OFF | `ON` and `OFF` segments driven as complements; never both lit |
| Astro icons (item 18) | `LCD_SEG_ASTRO_RISE` lit if `ch1_astro_mode == CHANNEL_MODE_SUNRISE_ON` **or** `ch2_astro_mode == CHANNEL_MODE_SUNRISE_ON`; `LCD_SEG_ASTRO_SET` analogously for `SUNSET_ON` |
| Week mask | Bits 0–6 of `ch*_week_mask` map to `LCD_SEG_CH*_WEEK_1` … `LCD_SEG_CH*_WEEK_7` |

---

## Data Flow

```
DateTime_Get()                  ──→  hour, minute, day_of_week
ParameterBlock_GetBlock(MODE)   ──→  mode, fmt_24h (TBD param)
ParameterBlock_GetBlock(CH_CFG) ──→  ch1_astro_mode, ch2_astro_mode
Scheduler_GetChannelState() (TBD) → ch1_output_on, ch2_output_on
                                     ch1_prog_active, ch2_prog_active
                                     ch1_week_mask, ch2_week_mask
```

`LUI_Poll()` collects the above on every main-loop call and rebuilds `HomeScreenData_t`. Because
the home screen is re-rendered every loop iteration, no explicit dirty-flag or invalidation
mechanism is needed for the initial implementation.

---

## Open Items

| # | Item | Owner |
|---|------|-------|
| 1 | Confirm COM/SEG pin assignments from schematic | Hardware |
| 2 | Confirm mux ratio and refresh frequency | Hardware |
| 3 | `Scheduler_GetChannelState()` API — not yet defined | Scheduler module |
| 4 | `fmt_24h` parameter — not yet in CfgDataStore parameter list | CfgDataStore |
| 5 | `ch*_week_mask` computation — depends on program store query API | Scheduler / CfgDataStore |
| 6 | Menu / button input design — deferred to a later design document | LUI |
