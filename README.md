# STM32 Simon Says

A four-button, four-LED memory game developed in Embedded C using the STM32F103RB microcontroller.

## Overview

The game generates random LED sequences that the player must memorize and reproduce using the corresponding push buttons. Each successful round increases the sequence length, up to a maximum of ten levels.

The game begins with a Knight Rider-style LED animation and includes separate victory and failure sequences.

## Features

- Randomized LED sequences across ten levels.
- Four push-button inputs and four LED outputs.
- Button debouncing and input validation.
- Software-based response timeout.
- Binary display of the successfully completed level.
- Victory and failure animations.
- Automatic game restart.

## Hardware

- STM32F103RB Nucleo development board
- Solderless Breadboard
- 10k Ohm bussed resistor network (4)
- 270 Ohm isolated resistor network (4)
- 4-position dipswitch 
- 4 LEDs (2 green and 2 red)

## Software and Tools

- Embedded C
- ARM Cortex-M3
- Keil μVision
- STM32 GPIO registers

## Implementation

The GPIO pins are configured through direct register manipulation. Button inputs are read through the GPIO input data registers, while LED outputs are controlled through the output data registers.

The game logic uses arrays to store randomly generated sequences, allowing the player to progress through increasingly difficult levels.

## Gameplay

1. A Knight Rider LED animation indicates that the game is ready.
2. The player presses any button to begin.
3. The LEDs display a sequence that the player must reproduce.
4. Each successful level adds another LED to the sequence.
5. An incorrect input or timeout triggers the failure sequence.
6. Completing all ten levels triggers the victory sequence.

## Project Status

Completed and individually implemented. The game operated as intended on the STM32 development board.

## Project Video 

[https://youtube.com/shorts/QZrxarr61Do?si=74QeFCeZ27S-ApGV](https://youtube.com/shorts/4-Lrxkdb-yk?si=-An8B2L0lImcx_w2)
