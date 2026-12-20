# Automotive Motor Controller and Fault Management System

## Overview

A host-based automotive ECU simulation developed in Embedded C
to demonstrate motor control, register manipulation, defensive
programming and fault management.

## Features

- 32-bit simulated hardware registers
- Motor enable and disable control
- Four motor speed levels
- Cooling fan management
- Critical fault detection
- Automatic motor shutdown
- Warning LED activation
- NULL pointer protection
- Invalid speed validation

## Technologies

- C11 / Embedded C
- GCC Compiler
- Visual Studio Code
- Windows PowerShell

## Control Register Architecture

| Bit | Function |
|-----|----------|
| 0 | Motor Enable |
| 1 | Cooling Fan |
| 2 | Warning LED |
| 5:4 | Motor Speed |
| 31 | System Enable |

## Status Register Architecture

| Bit | Function |
|-----|----------|
| 0 | System Ready |
| 8 | Over Temperature |
| 16 | Over Current |
| 31 | Critical Fault |

## Concepts Implemented

- Bitwise Operations
- Register Manipulation
- Bit Masking and Shifting
- Read-Modify-Write
- Volatile Registers
- Pointers
- Defensive Programming
- Input Validation

## Compilation

```bash
gcc -std=c11 -Wall -Wextra -Wconversion -Wformat=2 -Werror Project_Code.c -o Project_Code.exe
```

## Program Output

```text
Initial Control Register : 0x00000000
Control Register : 0x80000033
Status Register : 0x00000001
Status After Fault : 0x80000101
Critical Fault Detected
Motor Disabled
Warning LED Enabled
Cooling Fan Running
Final Control Register : 0x80000006
Invalid Speed Test : PASSED
NULL Pointer Test : PASSED
Control Register : 0x80000006
```

## Test Results

| Test | Result |
|------|--------|
| Motor Initialization | Passed |
| Speed Configuration | Passed |
| Critical Fault Handling | Passed |
| Invalid Speed Rejection | Passed |
| NULL Pointer Protection | Passed |
| Register Preservation | Passed |

## Limitations

This project simulates ECU registers on a host computer.
Physical microcontroller testing and concurrent register
access protection are outside its current scope.

## Author

Bhimasha Jamadar
Electronics and Telecommunication Engineering Graduate
Aspiring Embedded Software Engineer
