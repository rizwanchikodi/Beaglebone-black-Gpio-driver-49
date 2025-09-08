#include <linux/module.h>
#include <linux/init.h>
#include <linux/gpio.h>
#include <linux/kernel.h>

#define LED_GPIO 49   // GPIO number for BeagleBone Black (USR3 pin P9_23)

static int __init led_driver_init(void)
{
    int ret;

    pr_info("LED Driver: Init\n");

    // Request the GPIO
    ret = gpio_request(LED_GPIO, "LED_GPIO");
    if (ret) {
        pr_err("Failed to request GPIO %d\n", LED_GPIO);
        return ret;
    }

    // Set as output and turn LED ON
    gpio_direction_output(LED_GPIO, 1);
    pr_info("LED ON at GPIO %d\n", LED_GPIO);

    return 0;
}

static void __exit led_driver_exit(void)
{
    // Turn OFF LED before exiting
    gpio_set_value(LED_GPIO, 0);
    gpio_free(LED_GPIO);

    pr_info("LED Driver: Exit\n");
}

module_init(led_driver_init);
module_exit(led_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rizwan");
MODULE_DESCRIPTION("Simple LED Driver for BeagleBone Black");
//#define __ASM_DMA_NONCOHERENT_H
//#define __ASM_DMA_NONCOHERENT_H

