# STM32F7-MCU-Evaluation-Board-DES

Bare-metal drivers written from scratch for the **STM32F746ZG** on a **NUCLEO-F746ZG** board, following the same layered architecture and naming conventions I use in my [AVR](https://github.com/hussamalbahadli/AVR-MCU-Evaluation-Board-DES) and [STM32F103](https://github.com/hussamalbahadli/STM32-MCU-Evaluation-Board-DES) repositories.

> Personal training repository. Every driver is written by hand from the Reference Manual (RM0385) — no HAL, no CubeMX-generated code.

---

## Architecture

```
Driver/
 ├── LIB/            Generic types and macros — identical across MCUs
 ├── MCAL/           Hardware layer: touches registers directly
 │    ├── RCC/
 │    ├── GPIO/
 │    ├── STK/
 │    ├── NVIC/
 │    └── EXTI/
 ├── HAL/            Higher layer: uses MCAL, knows no registers
 └── SERVICES/       Generic services (scheduler, filters, ...)
Example/
 ├── 01_GPIO_Blink/     One main.c per example
 ├── 02_STK_Blink/
 ├── 03_STK_Interrupt/
 ├── 04_NVIC_Test/
 └── 05_EXTI_Button/
Project/
 ├── STM32F7_Drivers.uvprojx   One Keil project, one target per example
 └── Startup/                  Hand-written startup file (vector table, Reset_Handler)
```

Every driver consists of **four files**:

| File | Role |
|---|---|
| `X_interface.h` | The contract — what the user is allowed to do |
| `X_private.h` | Register addresses and bit positions |
| `X_config.h` | Build-time options the user edits |
| `X_program.c` | Implementation |

### Naming conventions
- Function parameters: `Copy_u8...`
- Local variables: `Local_u8...`
- Functions: `MODULE_voidName` / `MODULE_u8Name`

---

## Status

| Driver | Status |
|---|---|
| LIB | Done |
| RCC | Done — HSI system clock, peripheral clock enable/disable |
| GPIO | Done — pin mode (MODER/OTYPER/PUPDR packed in one byte), default speed from config, set/get/toggle through BSRR and IDR. Tested on the board |
| Startup | Done — vector table, stack in DTCM, FPU enable, weak default handlers |
| STK | Done — busy-wait delay, periodic callback in ticks or milliseconds; the millisecond version counts in software, so it is not limited by the 24-bit counter |
| NVIC | Done — enable/disable, set/clear pending, priority (4 bits, 0 = highest) |
| EXTI | Driver written — port, trigger, enable/disable, clear pending. Button example in progress |

### Examples

| Example | What it shows |
|---|---|
| `01_GPIO_Blink` | LD1 blinks from a busy loop — acceptance test for RCC and GPIO |
| `02_STK_Blink` | LD1 toggles every second, timed by SysTick |
| `03_STK_Interrupt` | LD1 toggles every 10 s from the SysTick interrupt while the main loop stays empty |
| `04_NVIC_Test` | EXTI0 and EXTI1 triggered in software to show preemption on LD1 and LD2 |
| `05_EXTI_Button` | In progress — button B1 raises EXTI13 and toggles LD1 |

---

## Why the F103 GPIO driver cannot be reused

The STM32F103 GPIO driver **will not work here at all**. This is not a small patch — the register model is completely different:

| F103 (Cortex-M3) | F746 (Cortex-M7) |
|---|---|
| `CRL` / `CRH` — 4 bits per pin | `MODER` — 2 bits per pin |
| Those 4 bits encode mode + type + speed together | Split into `MODER` + `OTYPER` + `OSPEEDR` + `PUPDR` |
| GPIO clock on `APB2ENR` | GPIO clock on `AHB1ENR` |

**But the API stays the same** — the function names, port IDs, pin IDs and mode names in `GPIO_interface.h` match the F103 driver. Only the values behind the mode names and the `_program.c` / `_private.h` files change. That is the point of the layered architecture: `Example/01_GPIO_Blink/main.c` builds and runs unchanged on both MCUs.

On the F746 one mode argument must configure three registers, so the mode is packed into one `u8`:

```
bits 7:5 unused | bits 4:3 MODER | bit 2 OTYPER | bits 1:0 PUPDR
GPIO_OUTPUT_PUSHPULL = 0x08   /* 000 01 0 00 */
```

`GPIO_voidSetPinDirection` unpacks it and writes each field with read-modify-write, so the other pins on the port are never touched.

---

## Board quick reference

| Signal | Pin |
|---|---|
| LD1 (green) | PB0 |
| LD2 (blue) | PB7 |
| LD3 (red) | PB14 |
| User button | PC13 |
| ST-LINK VCP (serial over USB) | USART3 — PD8 / PD9 |

HSI = 16 MHz · HSE from ST-LINK MCO = 8 MHz · Max core clock = 216 MHz

---

## Build

Keil MDK-ARM (uVision 5), Arm Compiler 6, MicroLIB. Open `Project/STM32F7_Drivers.uvprojx`, pick the example from the target list, build (F7) and flash over the on-board ST-LINK (F8).

- The drivers are added to the project once; every target shares them and adds its own `Example/NN_Name/main.c`.
- New example: copy an existing target, swap the `main.c`, and point its output folder to `Objects/<target>/`.
- Device pack: `Keil.STM32F7xx_DFP` 3.x. It no longer ships a startup component, so the startup file lives in `Project/Startup/` and only `CMSIS:CORE` is selected in the Run-Time Environment.

`Example/01_GPIO_Blink/main.c` is the acceptance test for RCC and GPIO: its logic is never changed to suit the drivers. It runs on the board — LD1 blinks. Its delay is a busy loop and is not calibrated; from `02_STK_Blink` on, timing comes from the STK driver.

---

## References

Official ST documents (download from ST — not stored in this repository):

- **RM0385** — Reference Manual (STM32F74x/75x) · **DS10916** — Datasheet (STM32F746ZG) · **PM0253** — Cortex-M7 Programming Manual → [STM32F746ZG documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32f746zg.html#documentation)
- **UM1974** — Nucleo-144 board user manual → [NUCLEO-F746ZG documentation](https://www.st.com/en/evaluation-tools/nucleo-f746zg.html#documentation)

My own notes on the Reference Manual: [Docs/RM0385_notes.md](Docs/RM0385_notes.md)
