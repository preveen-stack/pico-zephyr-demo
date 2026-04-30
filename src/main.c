#include <zephyr/kernel.h>
#include <zephyr/usb/usb_device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define PRIORITY_HIGH 1
#define PRIORITY_LOW 5

/* Work queue */
struct k_work my_work;

/* Timer */
struct k_timer my_timer;

/* High priority thread */
void high_thread(void *a, void *b, void *c)
{
    while (1) {
        printk("🔥 High priority thread running\n");
        k_msleep(500);
    }
}

/* Low priority thread */
void low_thread(void *a, void *b, void *c)
{
    while (1) {
        printk("🐢 Low priority thread running\n");
        k_msleep(1500);
    }
}

/* Work handler */
void work_handler(struct k_work *work)
{
    printk("⚙️ Work queue executed\n");
}

/* Timer handler */
void timer_handler(struct k_timer *timer)
{
    printk("⏱ Timer fired -> submitting work\n");
    k_work_submit(&my_work);
}

/* Thread definitions */
K_THREAD_DEFINE(high_tid, STACK_SIZE, high_thread, NULL, NULL, NULL,
                PRIORITY_HIGH, 0, 0);

K_THREAD_DEFINE(low_tid, STACK_SIZE, low_thread, NULL, NULL, NULL,
                PRIORITY_LOW, 0, 0);

int main(void)
{
    const struct device *dev;
    uint32_t dtr = 0;

    printk("Starting Zephyr RTOS Demo on Pico...\n");

    /* Enable USB */
    usb_enable(NULL);

    /* Wait for USB serial connection */
    dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));

    while (!dtr) {
        uart_line_ctrl_get(dev, UART_LINE_CTRL_DTR, &dtr);
        k_sleep(K_MSEC(100));
    }

    printk("USB Console connected!\n");

    /* Init work */
    k_work_init(&my_work, work_handler);

    /* Init timer */
    k_timer_init(&my_timer, timer_handler, NULL);
    k_timer_start(&my_timer, K_SECONDS(2), K_SECONDS(2));

    return 0;
}
