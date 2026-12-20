# TIMER0 Timing Calculations

Timer calculations for an external LED connected to PC0 (D0) on the Seeed Studio XIAO MG24 Sense.

The timer counts upward, and the application toggles the LED once per overflow.

## Configuration

| Parameter | Value |
| --- | --- |
| Timer | TIMER0 |
| Timer input clock | 80 MHz, assumed for these calculations |
| Prescaler | Divide by 16 |
| Counting mode | Up |
| TOP | 2,499,999 |
| Event checked | Overflow (`TIMER_IF_OF`) |

## Counter Tick Frequency

The prescaler divides the timer input clock.

```text
Tick frequency = input clock / prescaler
               = 80,000,000 / 16
               = 5,000,000 Hz
               = 5 MHz
```

The counter advances 5,000,000 times per second.

## Time per Tick

```text
Tick duration = prescaler / input clock
              = 16 / 80,000,000
              = 0.0000002 seconds
              = 0.2 microseconds
              = 200 nanoseconds
```

## Overflow Interval

Counting includes zero, so the number of ticks per overflow is TOP + 1.

```text
Ticks per overflow = TOP + 1
                   = 2,499,999 + 1
                   = 2,500,000 ticks
```

```text
Overflow interval = prescaler × (TOP + 1) / input clock
                  = 16 × 2,500,000 / 80,000,000
                  = 0.5 seconds
```

## Calculating TOP

Rearranging the formula:

```text
TOP = (desired interval × input clock / prescaler) - 1
    = (0.5 × 80,000,000 / 16) - 1
    = 2,499,999
```

The selected TOP must fit within the timer's supported counter width.

## LED Blink Period

Each overflow causes one toggle. Two toggles complete one on/off cycle.

```text
Time on  = 0.5 seconds
Time off = 0.5 seconds

Complete LED cycle = 2 × toggle interval
                   = 1 second

Blink frequency = 1 / complete LED cycle
                = 1 Hz
```

## Comparing Settings

All examples below assume an 80 MHz timer input clock.

| Prescaler | TOP | Time between toggles | Complete on/off cycle |
| --- | --- | --- | --- |
| 16 | 2,499,999 | 0.5 seconds | 1 second |
| 16 | 4,999,999 | 1 second | 2 seconds |
| 1024 | 2,499,999 | 32 seconds | 64 seconds |

Changing the prescaler from 16 to 1024 makes the interval 64 times longer:

```text
1024 / 16 = 64

New toggle interval = 0.5 × 64
                    = 32 seconds
```

## Checking the Actual Clock

The application reads the timer input clock with:

```c
viewer_freq = CMU_ClockFreqGet(cmuClock_TIMER0);
```

An 80 MHz input corresponds to `80000000` Hz. Enabling the clock does not itself configure its frequency.

If the actual timer input is 78 MHz, the same prescaler and TOP produce:

```text
Overflow interval = 16 × 2,500,000 / 78,000,000
                  ≈ 0.51282 seconds

Complete LED cycle ≈ 1.02564 seconds
```

Use the actual configured clock when calculating timing.

## Overflow Handling

```c
if (TIMER_IntGet(TIMER0) & TIMER_IF_OF) {
    *PORTC_DOUT ^= mask;
    TIMER_IntClear(TIMER0, TIMER_IF_OF);
}
```

- `& TIMER_IF_OF` checks whether the overflow bit is set, even if other flags are set.
- XOR toggles the selected GPIO output bit.
- Clearing the overflow flag acknowledges the event without changing TOP or resetting the counter.
- The application polls the flag; it does not use a timer interrupt handler.

The timer determines when overflow occurs. The LED changes state when the application loop handles that overflow, introducing a small software-dependent delay.
