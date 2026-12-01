#include <zephyr/shell/shell.h>
#include <zephyr/drivers/sensor.h>

const struct device *dev_shell = DEVICE_DT_GET_ANY(mau);

static struct sensor_value svv;

static int info(const struct shell *sh, size_t argc, char **argv)
{
	if (dev_shell == NULL) {
		shell_error(sh, "Sensor device not found");
		return -1;
	}

	shell_print(sh, "Device name: %s", dev_shell->name);
	shell_print(sh, "Device ready: %s", device_is_ready(dev_shell) ? "yes" : "no");

	return 0;
}

static int fetch(const struct shell *sh, size_t argc, char **argv)
{
	if (dev_shell == NULL || !device_is_ready(dev_shell)) {
		shell_error(sh, "fetch: sensor device is not ready");
		return -1;
	}

	int ret = sensor_sample_fetch(dev_shell);

	if (ret < 0) {
		shell_error(sh, "sensor_sample_fetch failed: %d", ret);
		return ret;
	}

	shell_info(sh, "Successfully fetched sensor data");
	return 0;
}

static int read(const struct shell *sh, size_t argc, char **argv)
{
	if (dev_shell == NULL || !device_is_ready(dev_shell)) {
		shell_error(sh, "read: sensor device is not ready");
		return -1;
	}

	int ret = sensor_channel_get(dev_shell, SENSOR_CHAN_GAUGE_STATE_OF_HEALTH, &svv);

	if (ret < 0) {
		shell_error(sh, "sensor_channel_get failed: %d", ret);
		return ret;
	}

	shell_print(sh, "Sensor value: %d.%06d", svv.val1, svv.val2);

	return 0;
}

/* Subcommands */
SHELL_STATIC_SUBCMD_SET_CREATE(sensor_subcommands,
			       SHELL_CMD(info, NULL, "Show sensor device information", info),
			       SHELL_CMD(fetch, NULL, "Fetch sensor data", fetch),
			       SHELL_CMD(read, NULL, "Read sensor data", read),
			       SHELL_SUBCMD_SET_END);

/* Root command */
SHELL_CMD_REGISTER(sensor, &sensor_subcommands, "Sensor commands", NULL);
