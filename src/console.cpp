#define RADIO_BOARD_AUTO

#include <HardwareSerial.h>
#include <RadioLib.h>
#include <RadioBoards.h>

#include "display.h"

extern Radio radio;

extern volatile bool console_loop_enable;
extern volatile bool fifo_empty;

extern uint8_t tx_data_buffer[2048];
extern int current_tx_total_length;
extern int current_tx_remaining_length;
extern int16_t radio_start_transmit_status;

extern float current_tx_frequency;
extern float current_tx_power;

// Since we're using AT commands, the console loop is simplified
// The main AT command processing is handled in main.cpp
void console_loop()
{
    // AT command processing is now handled in at_process_serial() in main.cpp
    // This function is kept for compatibility but doesn't need to do anything
    // since all serial communication is now handled by the AT protocol
    
    // If needed, you could add any additional console functionality here
    // that should run when console_loop_enable is true
}