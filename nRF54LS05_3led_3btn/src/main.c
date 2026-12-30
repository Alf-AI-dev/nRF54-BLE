
#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/logging/log.h>
#include "board_io.h"
#include "p2p_service.h"

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

/* Advertising packet: flags and name */
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME,
            sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};

/* Scan response: our service UUID */
static const struct bt_data sd[] = {
    BT_DATA_BYTES(BT_DATA_UUID128_ALL, P2P_SERVICE_UUID),
};

static void adv_work_handler(struct k_work *work)
{
    int err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_2, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));

    if (err) {
        LOG_ERR("Advertising failed (%d)", err);
    } else {
        LOG_INF("Advertising as %s", CONFIG_BT_DEVICE_NAME);
    }
}
static K_WORK_DEFINE(adv_work, adv_work_handler);

/* Old connection fully released: advertise again */
static void recycled(void)
{
    k_work_submit(&adv_work);
}

static void connected(struct bt_conn *conn, uint8_t err)
{
    LOG_INF("Connected: %s", bt_hci_err_to_str(err));
}

static void disconnected(struct bt_conn *conn, uint8_t reason)
{
    LOG_INF("Disconnected: %s", bt_hci_err_to_str(reason));
    for (uint8_t i = 0; i < IO_COUNT; i++) {
        board_led_set(i, false);
    }
}

BT_CONN_CB_DEFINE(conn_callbacks) = {
    .connected = connected,
    .disconnected = disconnected,
    .recycled = recycled,
};

static void button_changed(uint8_t index, bool pressed)
{
    int err = p2p_send_button(index, pressed);

    LOG_INF("Button %d %s%s", index, pressed ? "pressed" : "released", err ? " (no phone listening)" : "");
}

int main(void)
{
    int err = board_io_init(button_changed);

    if (!err) {
        err = bt_enable(NULL);
    }
    if (err) {
        LOG_ERR("Start-up failed (%d)", err);
        return 0;
    }

    k_work_submit(&adv_work);
    return 0;  /* callbacks do the rest */
}