/* Host simulation only. No physical peripherals are connected. */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

static volatile uint32_t hardware_control = 0U;
#define CONTROL_ADDRESS (&hardware_control)
#define CONTROL_REGISTER (*(CONTROL_ADDRESS))

static volatile uint32_t primary_temperature = 65U;
static volatile uint32_t backup_temperature = 70U;
static volatile uint32_t battery_voltage = 14U;

static const uint32_t minimum_voltage = 12U;
static const uint32_t temperature_threshold = 80U;
static const uint32_t critical_temperature = 100U;

static const volatile uint32_t *volatile active_sensor_ptr = &primary_temperature;
static const volatile uint32_t *const voltage_ptr = &battery_voltage;

#define MOTOR_ENABLE_MASK (UINT32_C(1) << 0U)
#define COOLING_FAN_MASK (UINT32_C(1) << 1U)
#define WARNING_LED_MASK (UINT32_C(1) << 2U)
#define BACKUP_SENSOR_MASK (UINT32_C(1) << 3U)
#define BATTERY_PROTECTION_MASK (UINT32_C(1) << 4U)
#define EMERGENCY_MASK (UINT32_C(1) << 5U)
#define SYSTEM_ENABLE_MASK (UINT32_C(1) << 31U)

static volatile uint32_t hardware_status = 0U;
static const volatile uint32_t *const status_ptr = &hardware_status;
#define SYSTEM_READY_MASK (UINT32_C(1) << 0U)
#define SENSOR_FAILURE_MASK (UINT32_C(1) << 1U)
#define BACKUP_FAILURE_MASK (UINT32_C(1) << 2U)

static void initialize_ecu(void)
{
    /* Initialization must never bypass a latched shutdown. */
    if ((CONTROL_REGISTER & EMERGENCY_MASK) != 0U)
    {
        CONTROL_REGISTER &= ~MOTOR_ENABLE_MASK;
        return;
    }
    CONTROL_REGISTER |= SYSTEM_ENABLE_MASK;
    hardware_status |= SYSTEM_READY_MASK;
    printf("System Enabled\n");
    if ((*status_ptr & SYSTEM_READY_MASK) != 0U)
    {
        CONTROL_REGISTER |= MOTOR_ENABLE_MASK;
        printf("System Ready\n");
        printf("Motor Enabled\n\n");
    }
    else
    {
        CONTROL_REGISTER &= ~MOTOR_ENABLE_MASK;
        printf("System Is Not Ready\n\n");
        printf("Motor Disabled\n\n");
    }
}

static bool select_temperature_sensor(void)
{
    const uint32_t status = *status_ptr;
    if ((status & SYSTEM_READY_MASK) == 0U)
    {
        printf("System Is Not Ready\n");
        return false;
    }
    if ((status & SENSOR_FAILURE_MASK) == 0U)
    {
        active_sensor_ptr = &primary_temperature;
        CONTROL_REGISTER &= ~BACKUP_SENSOR_MASK;
        printf("Active Sensor : Primary\n");
        return true;
    }
    else if ((status & BACKUP_FAILURE_MASK) == 0U)
    {
        active_sensor_ptr = &backup_temperature;
        CONTROL_REGISTER |= BACKUP_SENSOR_MASK;
        printf("Active Sensor : Backup\n");
        return true;
    }
    else
    {
        CONTROL_REGISTER &= ~BACKUP_SENSOR_MASK;
        printf("Both Temperature Sensors Failed\n");
        return false;
    }
}

static void update_cooling_and_warning(uint32_t temperature, uint32_t voltage)
{
    const bool high_temperature = (temperature >= temperature_threshold);
    const bool low_voltage = (voltage < minimum_voltage);
    if (high_temperature)
    {
        CONTROL_REGISTER |= COOLING_FAN_MASK;
        printf("Cooling Fan : ON\n");
    }
    else
    {
        CONTROL_REGISTER &= ~COOLING_FAN_MASK;
        printf("Cooling Fan : OFF\n");
    }
    if (high_temperature)
    {
        printf("High Temperature Detected\n");
    }
    if (low_voltage)
    {
        printf("Low Battery Voltage Detected\n");
    }
    const bool emergency_active =
        (CONTROL_REGISTER & EMERGENCY_MASK) != 0U;

    if ((high_temperature) || (low_voltage) || (emergency_active))
    {
        CONTROL_REGISTER |= WARNING_LED_MASK;
        printf("Warning LED : ON\n");
    }
    else
    {
        CONTROL_REGISTER &= ~WARNING_LED_MASK;
        printf("Warning LED : OFF\n");
    }
}

static void emergency_shutdown(void)
{
    /* Reapply protection on every fault, announce only the transition. */
    const uint32_t control = CONTROL_REGISTER;
    const uint32_t protection_mask =
        WARNING_LED_MASK | BATTERY_PROTECTION_MASK | EMERGENCY_MASK;
    CONTROL_REGISTER = (control & ~MOTOR_ENABLE_MASK) | protection_mask;
    if ((control & EMERGENCY_MASK) == 0U)
    {
        puts("Emergency Shutdown Activated");
        puts("Motor Disabled");
        puts("Battery Protection Enabled");
    }
}

static void check_emergency_conditions(uint32_t temperature, uint32_t voltage)
{
    const bool critical_temp_detected = (temperature >= critical_temperature);
    const bool low_voltage_detected = (voltage < minimum_voltage);
    if (critical_temp_detected)
    {
        printf("Critical Temperature Detected\n");
    }
    if (low_voltage_detected)
    {
        printf("Unsafe Battery Voltage Detected\n");
    }
    if ((critical_temp_detected) || (low_voltage_detected))
    {
        emergency_shutdown();
        return;
    }
}

static void monitor_temperature(void)
{
    if (!select_temperature_sensor())
    {
        printf("Temperature Reading Unavailable\n");
        CONTROL_REGISTER |= COOLING_FAN_MASK;
        printf("Cooling Fan : ON\n");
        emergency_shutdown();
        return;
    }
    const uint32_t temperature = *active_sensor_ptr;
    const uint32_t voltage = *voltage_ptr;
    printf("Temperature : %" PRIu32 " C\n", temperature);
    printf("Voltage : %" PRIu32 " V\n", voltage);
    update_cooling_and_warning(temperature, voltage);
    check_emergency_conditions(temperature, voltage);
}

static bool request_system_recovery(void)
{
    const uint32_t control = CONTROL_REGISTER;
    if ((control & SYSTEM_ENABLE_MASK) == 0U)
    {
        printf("Recovery Denied : System Disabled\n");
        return false;
    }
    if ((control & EMERGENCY_MASK) == 0U)
    {
        printf("Recovery Not Required\n");
        return false;
    }
    if (!select_temperature_sensor())
    {
        printf("Recovery Denied : Sensor or System Unavailable\n");
        return false;
    }
    const uint32_t temperature = *active_sensor_ptr;
    const uint32_t voltage = *voltage_ptr;

    printf("Temperature : %" PRIu32 " C\n", temperature);
    printf("Voltage : %" PRIu32 " V\n", voltage);

    const bool unsafe_temperature = (temperature >= temperature_threshold);
    const bool unsafe_voltage = (voltage < minimum_voltage);
    if (unsafe_temperature)
    {
        printf("Recovery Denied : Temperature Too High\n");
    }
    if (unsafe_voltage)
    {
        printf("Recovery Denied : Battery Voltage Too Low\n");
    }
    if (unsafe_temperature || unsafe_voltage)
    {
        return false;
    }
    printf("Safety Conditions Verified\n");
    static const uint32_t recovery_mask = EMERGENCY_MASK | BATTERY_PROTECTION_MASK | WARNING_LED_MASK | COOLING_FAN_MASK;
    CONTROL_REGISTER &= ~recovery_mask;
    printf("Emergency Protection Cleared\n");
    CONTROL_REGISTER |= MOTOR_ENABLE_MASK;
    printf("Motor Enabled\n");
    printf("Recovery Successful\n");
    return true;
}

static void display_ecu_status(void)
{
    printf(" ----- ECU Information ----- \n\n");
    printf("Control Register : 0x%08" PRIX32 "\n", CONTROL_REGISTER);
    printf("Status Register : 0x%08" PRIX32 "\n\n", *status_ptr);
    printf("Active Temperature : %" PRIu32 " C\n", *active_sensor_ptr);
    printf("Battery Voltage : %" PRIu32 " V\n", *voltage_ptr);
    printf("Backup Temperature : %" PRIu32 " C\n\n", backup_temperature);
    printf("-----  Safety Limits ----- \n\n");
    printf("Minimum Voltage : %" PRIu32 " V\n", minimum_voltage);
    printf("Temperature Threshold : %" PRIu32 " C\n", temperature_threshold);
    printf("Critical Temperature : %" PRIu32 " C\n\n", critical_temperature);
}

static void simulate_primary_failure(void)
{
    hardware_status |= SENSOR_FAILURE_MASK;
}

static void simulate_backup_failure(void)
{
    hardware_status |= BACKUP_FAILURE_MASK;
}

static void simulate_sensor_recovery(void)
{
    primary_temperature = 60U;
    backup_temperature = 65U;
    static const uint32_t failure_mask = BACKUP_FAILURE_MASK | SENSOR_FAILURE_MASK;
    hardware_status &= ~failure_mask;
}

static void display_registers(void)
{
    printf("Control Register : 0x%08" PRIX32 "\n",
           CONTROL_REGISTER);

    printf("Status Register : 0x%08" PRIX32 "\n\n",
           *status_ptr);
}

static void simulate_high_temperature(void)
{
    primary_temperature = 95U;
}

static void simulate_low_voltage(void)
{
    battery_voltage = 10U;
}

static void simulate_normal_conditions(void)
{
    primary_temperature = 65U;
    backup_temperature = 70U;
    battery_voltage = 14U;
}

static void simulate_critical_temperature(void)
{
    primary_temperature = 110U;
}

int main(void)
{
    printf("----- Automotive Battery Safety System -----\n\n");

    initialize_ecu();
    display_ecu_status();

    /* Stage 4A - Emergency Shutdown Testing */

    printf("----- Normal Operation -----\n");
    monitor_temperature();
    display_registers();

    printf("----- High Temperature -----\n");
    simulate_high_temperature();
    monitor_temperature();
    display_registers();

    printf("----- Critical Temperature -----\n");
    simulate_critical_temperature();
    monitor_temperature();
    display_registers();

    printf("----- Temperature Normal Again -----\n");
    simulate_normal_conditions();
    monitor_temperature();
    display_registers();

    printf("----- Low Voltage -----\n");
    simulate_low_voltage();
    monitor_temperature();
    display_registers();

    printf("----- Primary Sensor Failure -----\n");
    simulate_primary_failure();
    monitor_temperature();
    display_registers();

    printf("----- Both Sensors Failed -----\n");
    simulate_backup_failure();
    monitor_temperature();
    display_registers();

    printf("----- Sensors Restored -----\n");
    simulate_sensor_recovery();
    simulate_normal_conditions();
    monitor_temperature();
    display_registers();

    /* Stage 4B - Recovery Testing */

    printf("----- Test 1 : Normal Recovery -----\n");

    const bool test_1 = request_system_recovery();

    printf("Recovery Result : %s\n",
           test_1 ? "SUCCESS" : "REJECTED");

    display_registers();

    printf("----- Test 2 : Unnecessary Recovery -----\n");

    const bool test_2 = request_system_recovery();

    printf("Recovery Result : %s\n",
           test_2 ? "SUCCESS" : "REJECTED");

    display_registers();

    printf("----- Test 3 : Critical Temperature Recovery -----\n");

    simulate_critical_temperature();
    monitor_temperature();

    const bool test_3 = request_system_recovery();

    printf("Recovery Result : %s\n",
           test_3 ? "SUCCESS" : "REJECTED");

    display_registers();

    printf("----- Test 4 : Low Voltage Recovery -----\n");

    simulate_normal_conditions();
    simulate_low_voltage();
    monitor_temperature();

    const bool test_4 = request_system_recovery();

    printf("Recovery Result : %s\n",
           test_4 ? "SUCCESS" : "REJECTED");

    display_registers();

    printf("----- Test 5 : Sensor Failure Recovery -----\n");

    simulate_normal_conditions();
    simulate_primary_failure();
    simulate_backup_failure();
    monitor_temperature();

    const bool test_5 = request_system_recovery();

    printf("Recovery Result : %s\n",
           test_5 ? "SUCCESS" : "REJECTED");

    display_registers();

    printf("----- Test 6 : Final System Recovery -----\n");

    simulate_sensor_recovery();
    simulate_normal_conditions();
    monitor_temperature();

    const bool test_6 = request_system_recovery();

    printf("Recovery Result : %s\n",
           test_6 ? "SUCCESS" : "REJECTED");

    display_registers();

    return 0;
}
