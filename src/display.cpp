#include <U8g2lib.h>

// BANNER DISPLAY
#define BANNER "ttgo-fsk-tx"
#define FONT_BANNER u8g2_font_10x20_tr  // Larger font for banner
#define BANNER_HEIGHT 16                // Reduced height to move everything up
#define BANNER_MARGIN 2                 // Reduced margin to save space

#define FONT_DEFAULT u8g2_font_7x13_tr
#define FONT_BOLD u8g2_font_7x13B_tr
#define FONT_LINE_HEIGHT 14
#define FONT_TAB_START 42

U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

extern volatile bool console_loop_enable;
extern float current_tx_frequency;
extern float current_tx_power;
extern bool oled_active;

extern volatile bool console_loop_enable;
extern float current_tx_frequency;
extern float current_tx_power;

// Device state management (from main.cpp)
typedef enum {
    STATE_IDLE,
    STATE_WAITING_FOR_DATA,
    STATE_TRANSMITTING,
    STATE_ERROR
} device_state_t;

extern device_state_t device_state;

void display_panic()
{
    const int centerX = display.getWidth() / 2;
    const int centerY = display.getHeight() / 2;

    const char *message = "System halted";

    display.clearBuffer();

    display.setFont(u8g2_font_open_iconic_check_4x_t);
    display.drawGlyph(centerX - (32 / 2), centerY + (32 / 2), 66);

    display.setFont(u8g2_font_nokiafc22_tr);
    int width = display.getStrWidth(message);
    display.drawStr(centerX - (width / 2), centerY + 30, message);

    display.sendBuffer();
}

void display_setup()
{
    display.begin();
    display.clearBuffer();
}

void display_turn_off() {
    display.setPowerSave(1); // Turn off display
}

void display_turn_on() {
    display.setPowerSave(0); // Turn on display
}

void display_status()
{
    if (!oled_active) return; // Don't update if display is off
    String tx_power_str = String(current_tx_power, 1) + " dBm";
    String tx_frequency_str = String(current_tx_frequency, 4) + " MHz";
    String status_str;

    // Determine status based on device state
    switch (device_state) {
        case STATE_IDLE:
            status_str = "Ready";
            break;
        case STATE_WAITING_FOR_DATA:
            status_str = "Receiving Data...";
            break;
        case STATE_TRANSMITTING:
            status_str = "Transmitting...";
            break;
        case STATE_ERROR:
            status_str = "Error";
            break;
        default:
            status_str = "Unknown";
            break;
    }

    display.clearBuffer();

    // Draw banner at top - positioned properly with font ascent
    display.setFont(FONT_BANNER);
    int banner_width = display.getStrWidth(BANNER);
    int banner_x = (display.getWidth() - banner_width) / 2;
    display.drawStr(banner_x, BANNER_HEIGHT, BANNER);

    // Calculate starting position for status info (banner height + margin)
    int status_start_y = BANNER_HEIGHT + BANNER_MARGIN + FONT_LINE_HEIGHT;

    // Draw status info below banner
    display.setFont(FONT_DEFAULT);
    
    display.drawStr(0, status_start_y, "State:");
    display.drawStr(FONT_TAB_START, status_start_y, status_str.c_str());

    status_start_y += FONT_LINE_HEIGHT;
    display.drawStr(0, status_start_y, "Pwr:");
    display.drawStr(FONT_TAB_START, status_start_y, tx_power_str.c_str());

    status_start_y += FONT_LINE_HEIGHT;
    display.drawStr(0, status_start_y, "Freq:");
    display.drawStr(FONT_TAB_START, status_start_y, tx_frequency_str.c_str());

    display.sendBuffer();
}