#ifndef BOARD_IO_H
#define BOARD_IO_H

#include <stdbool.h>
#include <stdint.h>

#define IO_COUNT 3  /* LED0-LED2 and Button 0-Button 2 */

/* Called after every debounced press or release */
typedef void (*button_handler_t)(uint8_t index, bool pressed);

int board_io_init(button_handler_t handler);
void board_led_set(uint8_t index, bool on);

#endif /* BOARD_IO_H */