
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include "board_io.h"

/* Pins come from the board's devicetree, not from this file */
static const struct gpio_dt_spec leds[IO_COUNT] = {
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios),
    GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios),
    GPIO_DT_SPEC_GET(DT_ALIAS(led2), gpios),
};

void board_led_set(uint8_t index, bool on)
{
    if (index < IO_COUNT) {
        gpio_pin_set_dt(&leds[index], on);
    }
}

struct button {
    struct gpio_dt_spec pin;
    struct gpio_callback cb;       /* interrupt hook */
    struct k_work_delayable work;  /* debounce timer */
    bool pressed;                  /* last stable state */
};

static struct button buttons[IO_COUNT] = {
    { .pin = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios) },
    { .pin = GPIO_DT_SPEC_GET(DT_ALIAS(sw1), gpios) },
    { .pin = GPIO_DT_SPEC_GET(DT_ALIAS(sw2), gpios) },
};

static button_handler_t on_button;

/* Interrupt: only restart the 30 ms debounce timer */
static void button_isr(const struct device *port,struct gpio_callback *cb, uint32_t pins)
{
    struct button *b = CONTAINER_OF(cb, struct button, cb);

    k_work_reschedule(&b->work, K_MSEC(30));
}

/* The pin was quiet for 30 ms: read its real state */
static void button_work(struct k_work *work)
{
    struct k_work_delayable *dw = k_work_delayable_from_work(work);
    struct button *b = CONTAINER_OF(dw, struct button, work);
    bool pressed = gpio_pin_get_dt(&b->pin) > 0;

    if (pressed != b->pressed) {
        b->pressed = pressed;
        on_button(b - buttons, pressed);
    }
}

static int button_init(struct button *b)
{
    int err = gpio_pin_configure_dt(&b->pin, GPIO_INPUT);

    if (err) {
        return err;
    }

    k_work_init_delayable(&b->work, button_work);
    gpio_init_callback(&b->cb, button_isr, BIT(b->pin.pin));

    err = gpio_add_callback_dt(&b->pin, &b->cb);
    if (err) {
        return err;
    }

    return gpio_pin_interrupt_configure_dt(&b->pin,GPIO_INT_EDGE_BOTH);
}

int board_io_init(button_handler_t handler)
{
    int err = 0;

    on_button = handler;

    for (int i = 0; i < IO_COUNT && !err; i++) {
        if (!gpio_is_ready_dt(&leds[i]) ||
            !gpio_is_ready_dt(&buttons[i].pin)) {
            return -ENODEV;
        }

        err = gpio_pin_configure_dt(&leds[i], GPIO_OUTPUT_INACTIVE);
        if (!err) {
            err = button_init(&buttons[i]);
        }
    }

    return err;
}