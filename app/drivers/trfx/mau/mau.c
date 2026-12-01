#include "zephyr/drivers/sensor.h"
#include "zephyr/drivers/gpio.h"
#include "zephyr/sys/printk.h"

#define DT_DRV_COMPAT mau

struct mau_config {
	struct gpio_dt_spec led;
};

static int sensor_channel_get_impl(const struct device *dev, enum sensor_channel chan,
				   struct sensor_value *sensor_value)
{
	printk("Got channel %d\n", chan);
	const struct mau_config *config = dev->config;
	gpio_pin_set_dt(&config->led, 0);
	return 0;
}

static int sensor_sample_fetch_impl(const struct device *dev, enum sensor_channel chan)
{
	printk("Got fetch %d\n", chan);
	const struct mau_config *config = dev->config;
	gpio_pin_set_dt(&config->led, 1);
	return 0;
}

static DEVICE_API(sensor, phew) = {
	.sample_fetch = sensor_sample_fetch_impl,
	.channel_get = sensor_channel_get_impl,
};

static int init(const struct device *dev)
{
    const struct mau_config *config = dev->config;
    const struct gpio_dt_spec led = config->led;
    if (!gpio_is_ready_dt(&led)) {
		return ENODEV;
	}

    //GPIO_OUTPUT_INACTIVE
	if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE) < 0) {
		return ENODEV;
	}
	printk("Device initiated\n");
	return 0;
}

// DEVICE_DT_INST_DEFINE(0, init, NULL, NULL, NULL, POST_KERNEL, 80, &phew);
#define LED_NODE DT_ALIAS(app_led)

static const struct mau_config config = {
    // .led = GPIO_DT_SPEC_INST_GET(0, led_gpios),
    .led = GPIO_DT_SPEC_GET(LED_NODE, gpios),
    // .led = GPIO_DT_SPEC_GET(LED0_NODE, gpios),
};

DEVICE_DT_INST_DEFINE(0, init, NULL, NULL, &config, POST_KERNEL, 80, &phew);
