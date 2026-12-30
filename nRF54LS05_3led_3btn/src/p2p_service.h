
#ifndef P2P_SERVICE_H
#define P2P_SERVICE_H

#include <stdbool.h>
#include <stdint.h>
#include <zephyr/bluetooth/uuid.h>

/* Same UUIDs as ST's BLE_p2pServer example */
#define P2P_SERVICE_UUID BT_UUID_128_ENCODE( \
    0x0000fe40, 0xcc7a, 0x482a, 0x984a, 0x7f2ed5b3e58f)
#define P2P_LED_UUID BT_UUID_128_ENCODE( \
    0x0000fe41, 0x8e22, 0x4541, 0x9d4c, 0x21edae82ed19)
#define P2P_BUTTON_UUID BT_UUID_128_ENCODE( \
    0x0000fe42, 0x8e22, 0x4541, 0x9d4c, 0x21edae82ed19)

int p2p_send_button(uint8_t index, bool pressed);

#endif