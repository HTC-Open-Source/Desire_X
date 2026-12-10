/*
 * Copyright (C) 2009 Google, Inc.
 * Copyright (C) 2009-2011 HTC Corporation.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/delay.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/rfkill.h>
#include <linux/gpio.h>
#include <asm/mach-types.h>

//#include <mach/htc_sleep_clk.h>
//#include <mach/htc_fast_clk.h>

//#include "board-protodcg.h"

#define PROTODCG_GPIO_BT_UART1_RTS        (43)
#define PROTODCG_GPIO_BT_UART1_CTS        (44)
#define PROTODCG_GPIO_BT_UART1_RX         (45)
#define PROTODCG_GPIO_BT_UART1_TX         (46)
#define PROTODCG_GPIO_BT_RESET_N          (59)
#define PROTODCG_GPIO_BT_HOST_WAKE        (39)
#define PROTODCG_GPIO_BT_WAKE             (9)
#define PROTODCG_GPIO_BT_SD_N             (23)


static struct rfkill *bt_rfk;
static const char bt_name[] = "bcm4330";

/* bt on configuration */
static uint32_t protodcg_bt_on_table[] = {

	/* BT_RTS */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_RTS,
				2,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_8MA),
	/* BT_CTS */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_CTS,
				2,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_8MA),
	/* BT_RX */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_RX,
				2,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_8MA),
	/* BT_TX */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_TX,
				2,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_8MA),

#if 0
	/* BT_HOST_WAKE */
	GPIO_CFG(PROTODCG_GPIO_BT_HOST_WAKE,
				0,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_4MA),
#endif
	/* BT_CHIP_WAKE */
	GPIO_CFG(PROTODCG_GPIO_BT_WAKE,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_4MA),
	/* BT_RESET_N */
	GPIO_CFG(PROTODCG_GPIO_BT_RESET_N,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_4MA),
	/* BT_EN */
	GPIO_CFG(PROTODCG_GPIO_BT_SD_N,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_4MA),
};

/* bt off configuration */
static uint32_t protodcg_bt_off_table[] = {

	/* BT_RTS */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_RTS,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_8MA),
	/* BT_CTS */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_CTS,
				0,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_8MA),
	/* BT_RX */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_RX,
				0,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_8MA),
	/* BT_TX */
	GPIO_CFG(PROTODCG_GPIO_BT_UART1_TX,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_8MA),

	/* BT_RESET_N */
	GPIO_CFG(PROTODCG_GPIO_BT_RESET_N,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_4MA),
	/* BT_EN */
	GPIO_CFG(PROTODCG_GPIO_BT_SD_N,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_4MA),
#if 0
	/* BT_HOST_WAKE */
	GPIO_CFG(PROTODCG_GPIO_BT_HOST_WAKE,
				0,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_4MA),
#endif
	/* BT_CHIP_WAKE */
	GPIO_CFG(PROTODCG_GPIO_BT_WAKE,
				0,
				GPIO_CFG_OUTPUT,
				GPIO_CFG_NO_PULL,
				GPIO_CFG_4MA),
};


static uint32_t protodcg_bt_host_wake_table[] = {
	GPIO_CFG(PROTODCG_GPIO_BT_HOST_WAKE,
				0,
				GPIO_CFG_INPUT,
				GPIO_CFG_PULL_UP,
				GPIO_CFG_4MA),
};

static uint32_t protodcg_bt_host_wake_pull_down_table[] = {
        GPIO_CFG(PROTODCG_GPIO_BT_HOST_WAKE,
                                0,
                                GPIO_CFG_INPUT,
                                GPIO_CFG_PULL_DOWN,
                                GPIO_CFG_4MA),
};

static void config_bt_table(uint32_t *table, int len)
{
	int n, rc;
	for (n = 0; n < len; n++) {
		rc = gpio_tlmm_config(table[n], GPIO_CFG_ENABLE);
		if (rc) {
			pr_err("[BT]%s: gpio_tlmm_config(%#x)=%d\n",
				__func__, table[n], rc);
			break;
		}
	}
}

static void protodcg_config_bt_on(void)
{
	printk(KERN_INFO "[BT]== R ON ==\n");

	/* set bt on configuration*/
	config_bt_table(protodcg_bt_on_table,
				ARRAY_SIZE(protodcg_bt_on_table));

	config_bt_table(protodcg_bt_host_wake_table,
				ARRAY_SIZE(protodcg_bt_host_wake_table));

	mdelay(2);

	/* BT_RESET_N */
	gpio_set_value(PROTODCG_GPIO_BT_RESET_N, 0);
	mdelay(1);

	/* BT_EN */
	gpio_set_value(PROTODCG_GPIO_BT_SD_N, 0);
	mdelay(5);

	/* BT_EN */
	gpio_set_value(PROTODCG_GPIO_BT_SD_N, 1);
	mdelay(1);

	/* BT_RESET_N */
	gpio_set_value(PROTODCG_GPIO_BT_RESET_N, 1);
	mdelay(2);

	//temp set low before sleep mode ready
	gpio_set_value(PROTODCG_GPIO_BT_WAKE, 0);
}

static void protodcg_config_bt_off(void)
{
	/* BT_RESET_N */
	gpio_set_value(PROTODCG_GPIO_BT_RESET_N, 0);

	/* BT_SHUTDOWN_N */
	gpio_set_value(PROTODCG_GPIO_BT_SD_N, 0);

	/* set bt off configuration*/
	config_bt_table(protodcg_bt_off_table,
				ARRAY_SIZE(protodcg_bt_off_table));

	config_bt_table(protodcg_bt_host_wake_pull_down_table,
				ARRAY_SIZE(protodcg_bt_host_wake_pull_down_table));

	/* BT_RTS */
	gpio_set_value(PROTODCG_GPIO_BT_UART1_RTS, 1);

	/* BT_CTS */

	/* BT_TX */
	gpio_set_value(PROTODCG_GPIO_BT_UART1_TX, 1);

	/* BT_RX */


	/* BT_HOST_WAKE */

	/* BT_CHIP_WAKE */
	gpio_set_value(PROTODCG_GPIO_BT_WAKE, 0);

	printk(KERN_INFO "[BT]== R OFF ==\n");}

static int bluetooth_set_power(void *data, bool blocked)
{
	if (!blocked)
		protodcg_config_bt_on();
	else
		protodcg_config_bt_off();

	return 0;
}

static struct rfkill_ops protodcg_rfkill_ops = {
	.set_block = bluetooth_set_power,
};

static int protodcg_rfkill_probe(struct platform_device *pdev)
{
	int rc = 0;
	bool default_state = true;  /* off */

	/* always turn on clock? */
	/* htc_wifi_bt_sleep_clk_ctl(CLK_ON, ID_BT);
	mdelay(2); */

	bluetooth_set_power(NULL, default_state);

	bt_rfk = rfkill_alloc(bt_name, &pdev->dev, RFKILL_TYPE_BLUETOOTH,
				&protodcg_rfkill_ops, NULL);
	if (!bt_rfk) {
		rc = -ENOMEM;
		goto err_rfkill_alloc;
	}

	rfkill_set_states(bt_rfk, default_state, false);

	/* userspace cannot take exclusive control */

	rc = rfkill_register(bt_rfk);
	if (rc)
		goto err_rfkill_reg;

	return 0;

err_rfkill_reg:
	rfkill_destroy(bt_rfk);
err_rfkill_alloc:
	return rc;
}

static int protodcg_rfkill_remove(struct platform_device *dev)
{
	rfkill_unregister(bt_rfk);
	rfkill_destroy(bt_rfk);
	return 0;
}

static struct platform_driver protodcg_rfkill_driver = {
	.probe = protodcg_rfkill_probe,
	.remove = protodcg_rfkill_remove,
	.driver = {
		.name = "protodcg_rfkill",
		.owner = THIS_MODULE,
	},
};

static int __init protodcg_rfkill_init(void)
{
//	if (!machine_is_protodcg() || machine_is_protodug() || machine_is_magnids() || machine_is_protodcg())
//		return 0;

	return platform_driver_register(&protodcg_rfkill_driver);
}

static void __exit protodcg_rfkill_exit(void)
{
	platform_driver_unregister(&protodcg_rfkill_driver);
}

module_init(protodcg_rfkill_init);
module_exit(protodcg_rfkill_exit);
MODULE_DESCRIPTION("protodcg rfkill");
MODULE_AUTHOR("htc_ssdbt <htc_ssdbt@htc.com>");
MODULE_LICENSE("GPL");
