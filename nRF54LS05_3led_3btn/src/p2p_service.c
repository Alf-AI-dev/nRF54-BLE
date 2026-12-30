
#include <string.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/logging/log.h>
#include "board_io.h"
#include "p2p_service.h"

LOG_MODULE_REGISTER(p2p, LOG_LEVEL_INF);

static const struct bt_uuid_128 service_uuid = BT_UUID_INIT_128(P2P_SERVICE_UUID);
static const struct bt_uuid_128 led_uuid = BT_UUID_INIT_128(P2P_LED_UUID);
static const struct bt_uuid_128 button_uuid = BT_UUID_INIT_128(P2P_BUTTON_UUID);

static uint8_t last_cmd[2];  /* last LED message received */

static ssize_t led_read(struct bt_conn *conn,const struct bt_gatt_attr *attr, void *buf,uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset,last_cmd, sizeof(last_cmd));
}

/* cmd[0]: LED 1 to 3, or 0 for all.  cmd[1]: 1 on, 0 off */
static ssize_t led_write(struct bt_conn *conn,const struct bt_gatt_attr *attr, const void *buf,uint16_t len, uint16_t offset, uint8_t flags)
{
    const uint8_t *cmd = buf;

    if (offset != 0 || len != 2) {
        return BT_GATT_ERR(BT_ATT_ERR_INVALID_ATTRIBUTE_LEN);
    }
    if (cmd[0] > IO_COUNT || cmd[1] > 1) {
        return BT_GATT_ERR(BT_ATT_ERR_VALUE_NOT_ALLOWED);
    }
    for (uint8_t i = 0; i < IO_COUNT; i++) {
        if (cmd[0] == 0 || cmd[0] == i + 1) {
            board_led_set(i, cmd[1]);
        }
    }
    memcpy(last_cmd, cmd, sizeof(last_cmd));
    LOG_INF("LED command %02x %02x", cmd[0], cmd[1]);
    return len;
}

static void button_ccc_changed(const struct bt_gatt_attr *attr, uint16_t value)
{
    LOG_INF("Notifications %s", value ? "on" : "off");
}

BT_GATT_SERVICE_DEFINE(p2p_service,
    BT_GATT_PRIMARY_SERVICE(&service_uuid),
    BT_GATT_CHARACTERISTIC(&led_uuid.uuid,
        BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE |
        BT_GATT_CHRC_WRITE_WITHOUT_RESP,
        BT_GATT_PERM_READ | BT_GATT_PERM_WRITE,
        led_read, led_write, NULL),
    BT_GATT_CHARACTERISTIC(&button_uuid.uuid,
        BT_GATT_CHRC_NOTIFY,
        BT_GATT_PERM_NONE, NULL, NULL, NULL),
    BT_GATT_CCC(button_ccc_changed,
        BT_GATT_PERM_READ | BT_GATT_PERM_WRITE),
);

/* msg[0]: button 1 to 3.  msg[1]: 1 pressed, 0 released */
int p2p_send_button(uint8_t index, bool pressed)
{
    uint8_t msg[2] = { index + 1, pressed ? 1 : 0 };

    return bt_gatt_notify_uuid(NULL, &button_uuid.uuid, p2p_service.attrs, msg, sizeof(msg));
}