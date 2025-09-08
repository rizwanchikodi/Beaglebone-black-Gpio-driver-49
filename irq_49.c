#include <linux/module.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/gpio.h>
#include <linux/irq.h>

#define GPIO_NUM 49   // GPIO1_17 = (1*32 + 17) = 49 (P9_23 pin)

static int irq_number;

// Interrupt handler (runs in interrupt context)
static irqreturn_t button_irq_handler(int irq, void *dev_id)
{
    pr_info("Button pressed! IRQ triggered on GPIO %d\n", GPIO_NUM);
    return IRQ_HANDLED;
}

static int __init gpio_irq_example_init(void)
{
    int result;

    // Request GPIO
    result = gpio_request(GPIO_NUM, "my_button_gpio");
    if (result) {
        pr_err("Failed to request GPIO %d\n", GPIO_NUM);
        return result;
    }

    // Set as input
    gpio_direction_input(GPIO_NUM);

    // Map GPIO to IRQ
    irq_number = gpio_to_irq(GPIO_NUM);
    if (irq_number < 0) {
        pr_err("Failed to map GPIO to IRQ\n");
        gpio_free(GPIO_NUM);
        return irq_number;
    }

    // Request IRQ (falling edge trigger)
    result = request_irq(irq_number, button_irq_handler,
                         IRQF_TRIGGER_FALLING,
                         "my_button_irq", NULL);
    if (result) {
        pr_err("Failed to request IRQ\n");
        gpio_free(GPIO_NUM);
        return result;
    }

    pr_info("GPIO IRQ example loaded. Press button on GPIO %d (P9_23)\n", GPIO_NUM);
    return 0;
}

static void __exit gpio_irq_example_exit(void)
{
    free_irq(irq_number, NULL);
    gpio_free(GPIO_NUM);
    pr_info("GPIO IRQ example unloaded\n");
}

module_init(gpio_irq_example_init);
module_exit(gpio_irq_example_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rizwan");
MODULE_DESCRIPTION("BeagleBone Black GPIO IRQ Example");

