#include<zephyr/init.h>
#include<zephyr/kernel.h>

static int board_esp32_devkitc_sc_procpu_init(void) {
    printk("Board Initialized\n");
    return 0;
}
SYS_INIT(board_esp32_devkitc_sc_procpu_init, PRE_KERNEL_1, 0);
