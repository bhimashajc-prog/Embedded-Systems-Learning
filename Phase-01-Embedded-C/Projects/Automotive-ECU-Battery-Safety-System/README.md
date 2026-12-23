# Automotive ECU battery safety and thermal management

Bhimasha Jamadar • Embedded C learning project • Chapter 02

This single-threaded C11 simulation uses volatile variables to model registers on a laptop. It demonstrates sensor selection, bit masks, temperature monitoring and explicit recovery. All thresholds are illustrative. There is no physical hardware, concurrency model or production safety validation.

## Run in Windows PowerShell with GCC

Extract the ZIP and open the Battery-ECU folder. Compile each program separately. The test file includes the demo source to access its private functions.

```powershell
gcc -std=c11 -Wall -Wextra -Wconversion -Wformat=2 -Werror Project_Code.c -o demo.exe
.\demo.exe
gcc -std=c11 -Wall -Wextra -Wconversion -Wformat=2 -Werror tests.c -o tests.exe
.\tests.exe
$LASTEXITCODE
```

The demo prints six recovery decisions. Tests print each comparison and exit with 0 on success or 1 on failure. See test-results.txt for the recorded GCC run. Each check compares the full control register. The result_ok column covers extra checks such as the recovery return value or unchanged status bits where applicable.

## Register map

| Register | Bits |
|---|---|
| Control | 0 motor, 1 fan, 2 LED, 3 backup selected, 4 protection, 5 emergency, 31 system enabled |
| Status | 0 ready, 1 primary failed, 2 backup failed |

The primary sensor takes priority. At 80 C the fan and warning LED activate. At 100 C or below 12 V the motor shuts down. A missing ready signal or two failed sensors also trigger shutdown and force the fan on. Normal readings alone leave the emergency latched.

An explicit recovery request checks system enable, emergency state, readiness, sensor availability, temperature below 80 C and voltage at least 12 V. A healthy backup is sufficient. Successful recovery clears the latch and enables the simulated motor.

## Stage 5 changes

Added automated tests, a guard against restarting through repeated initialization, and one shutdown announcement per emergency. The original demo still runs separately. The first 11 test cases start independently. The remaining checks exercise state transitions in sequence.
