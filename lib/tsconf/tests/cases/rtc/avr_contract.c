#include <string.h>
#include <tsconf/rtc.h>
#include <zx/ps2.h>
#include <zx_test.h>

static void check_clock(void) {
    const zx_datetime_t binary = {58, 49, 17, 4, 23, 11, 26};
    const zx_datetime_t bcd = {0x58, 0x49, 0x17, 4, 0x23, 0x11, 0x26};
    const zx_rtc_index_t fields[] = {ZX_RTC_SECONDS, ZX_RTC_MINUTES, ZX_RTC_HOURS, ZX_RTC_WEEKDAY,
                                     ZX_RTC_DAY,     ZX_RTC_MONTH,   ZX_RTC_YEAR};
    const uint8_t *binary_bytes = (const uint8_t *)&binary;
    zx_datetime_t date = bcd;
    uint8_t format;

    ZX_ASSERT(zx_rtc_read_datetime(0, ZX_RTC_BINARY) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_rtc_read_datetime(&date, (zx_rtc_format_t)2) == ZX_INVALID_ARGUMENT &&
              memcmp(&date, &bcd, sizeof(date)) == 0);
    ZX_ASSERT(zx_rtc_read_datetime(&date, ZX_RTC_BINARY) == ZX_OK &&
              memcmp(&date, &binary, sizeof(date)) == 0);
    ZX_ASSERT(zx_rtc_read(ZX_RTC_CONTROL_B, &format) == ZX_OK && format == 2);

    ZX_ASSERT(zx_rtc_write(ZX_RTC_CONTROL_B, 6) == ZX_OK);
    for (uint8_t i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i)
        ZX_ASSERT(zx_rtc_write(fields[i], binary_bytes[i]) == ZX_OK);
    ZX_ASSERT(zx_rtc_read_datetime(&date, ZX_RTC_BCD) == ZX_OK &&
              memcmp(&date, &bcd, sizeof(date)) == 0);
    ZX_ASSERT(zx_rtc_read(ZX_RTC_CONTROL_B, &format) == ZX_OK && format == 6);
    zx_test_step_marker("clock-formats");
}

static void check_versions(void) {
    zx_avr_version_t version;

    ZX_ASSERT(zx_read_avr_version(ZX_AVR_WINDOW_VERSION, &version) == ZX_UNSAFE_CONTEXT);
    ZX_ASSERT(zx_avr_window_select(ZX_AVR_WINDOW_MODES) == ZX_OK);
    ZX_ASSERT(zx_read_avr_version(ZX_AVR_WINDOW_VERSION, &version) == ZX_OK &&
              memcmp(version.name, "ZXEvo", 5) == 0);
    ZX_ASSERT(zx_read_avr_version(ZX_AVR_WINDOW_BOOTLOADER, &version) == ZX_OK &&
              memcmp(version.name, "ZXEvoAVRBoot", sizeof(version.name)) == 0);
    zx_test_step_marker("avr-metadata");
}

static void check_eeprom(void) {
    const uint16_t end = 4096u;
    /* The first and last bytes use FFh in neighboring banks. */
    const uint8_t pattern[17] = {0x12, 0x34, 0x56, 0x78, 0xff, 0xab, 0xcd, 0xef, 0x01,
                                 0x23, 0x45, 0x67, 0x89, 0xa5, 0x5a, 0x11, 0x99};
    const uint16_t start = end - sizeof(pattern);
    uint8_t backup[sizeof(pattern)], readback[sizeof(pattern)];
    zx_rtc_control_c_t control;
    uint8_t bank;
    zx_status_t status = zx_eeprom_read(start, backup, sizeof(backup));

    ZX_ASSERT(status == ZX_OK);
    if (status != ZX_OK) return;
    ZX_ASSERT(zx_eeprom_write(end - 1, pattern, 2) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_eeprom_read(65535u, readback, 2) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_eeprom_read(end, 0, 0) == ZX_OK);

    ZX_ASSERT(zx_rtc_write(ZX_RTC_CONTROL_A, 0x7f) == ZX_OK);
    ZX_ASSERT(zx_rtc_write(ZX_RTC_CONTROL_C, 0x82) == ZX_OK);
    ZX_ASSERT(zx_eeprom_write(start, pattern, sizeof(pattern)) == ZX_OK);
    ZX_ASSERT(zx_rtc_control_c_read(&control) == ZX_OK && control.eeprom_window &&
              control.caps_led);

    ZX_ASSERT(zx_rtc_write(ZX_RTC_CONTROL_C, 2) == ZX_OK);
    ZX_ASSERT(zx_eeprom_read(start, readback, sizeof(readback)) == ZX_OK &&
              memcmp(readback, pattern, sizeof(pattern)) == 0);
    ZX_ASSERT(zx_rtc_read(ZX_RTC_CONTROL_A, &bank) == ZX_OK && bank == 0x7f);
    ZX_ASSERT(zx_rtc_control_c_read(&control) == ZX_OK && !control.eeprom_window &&
              control.caps_led);
    ZX_ASSERT(zx_eeprom_write(start, backup, sizeof(backup)) == ZX_OK);
    zx_test_step_marker("eeprom-bank-boundary");
}

static uint8_t wait_scancode(void) {
    uint16_t polls = 4000;
    do {
        uint8_t code;
        if (zx_ps2_scancode_read(&code) != ZX_OK) break;
        if (code != ZX_PS2_SCANCODE_EMPTY) return code;
    } while (--polls);
    return ZX_PS2_SCANCODE_EMPTY;
}

static void check_ps2(void) {
    uint16_t modifiers;

    ZX_ASSERT(zx_ps2_modifiers(&modifiers) == ZX_OK &&
              modifiers == (ZX_PS2_LCTRL | ZX_PS2_RSHIFT | ZX_PS2_LWIN | ZX_PS2_MENU));
    ZX_ASSERT(zx_ps2_log_clear() == ZX_OK);
    zx_test_step_marker("inject-a");
    ZX_ASSERT(wait_scancode() == 0x1c);
    ZX_ASSERT(wait_scancode() == 0xf0);
    ZX_ASSERT(wait_scancode() == 0x1c);
    zx_test_step_marker("ps2-modifiers-and-log");
}

static void check_control(void) {
    zx_rtc_control_c_t state;

    ZX_ASSERT(zx_rtc_write(ZX_RTC_CONTROL_C, 0x80) == ZX_OK);
    ZX_ASSERT(zx_caps_led_set(1) == ZX_OK);
    ZX_ASSERT(zx_rtc_control_c_read(&state) == ZX_OK && state.caps_led && state.eeprom_window);
    ZX_ASSERT(zx_caps_led_set(0) == ZX_OK);
    ZX_ASSERT(zx_rtc_control_c_read(&state) == ZX_OK && !state.caps_led && state.eeprom_window);
    ZX_ASSERT(zx_rtc_write(ZX_RTC_CONTROL_C, 0) == ZX_OK);
    zx_test_step_marker("rtc-control-c");
}

int main(void) {
    zx_test_init();
    ts_rtc_set_enabled(1);
    check_clock();
    check_versions();
    check_eeprom();
    check_ps2();
    check_control();
    ts_rtc_set_enabled(0);
    zx_test_finish();
    return 0;
}
