#include <zephyr/shell/shell.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include "trfx_mau.h"

#define COUNTER_MIN CONFIG_TRFX_MAU_COUNTER_MIN
#define COUNTER_MAX CONFIG_TRFX_MAU_COUNTER_MAX

static int sensor_set_value(const struct shell *sh, size_t argc, char **argv)
{

	// argv[0] = "set"
	// argv[1] = "<value>"

	if (argc != 2) {
		shell_error(sh, "Usage: set <value>  must have exactly 1 argument");
		return -EINVAL;
	}

	char *endptr;
	errno = 0;

	long value = strtol(argv[1], &endptr, 10);

	if (errno == ERANGE || *argv[1] == '\0' || *endptr != '\0' || value < INT_MIN ||
	    value > INT_MAX) {
		shell_error(sh, "Argument must be an integer");
		return -EINVAL;
	}

	if (value < COUNTER_MIN || value > COUNTER_MAX) {
		shell_error(sh, "Value must be between %d and %d", COUNTER_MIN, COUNTER_MAX);
		return -EINVAL;
	}
	const struct device *dev = DEVICE_DT_GET_ANY(mau);

	int number = (int)value;
	int ret = trfx_mau_set_counter(dev, number);
	if (ret < 0) {
		shell_error(sh, "Failed to set counter: %d", ret);
		return ret;
	}

	shell_print(sh, "Counter successfully set to %d", number);
	return 0;
};

SHELL_STATIC_SUBCMD_SET_CREATE(sub_sensor_set,
			       SHELL_CMD_ARG(set, NULL, "Set sensor value", sensor_set_value, 2, 0),
			       SHELL_SUBCMD_SET_END, );
SHELL_CMD_REGISTER(sensor, &sub_sensor_set, "Sensor commands", NULL);
