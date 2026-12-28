/*
 * Copyright (c) 2012-2014 Wind River Systems, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#define LED0_NODE DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

void led_work_handler(struct k_work *work)
{
	gpio_pin_toggle_dt(&led);
}

K_WORK_DEFINE(led_work, led_work_handler);

void led_timer_handler(struct k_timer *t)
{
	//Since timer is called from ISR context, we need to submit the work to be executed in thread context
	k_work_submit(&led_work);
}

K_TIMER_DEFINE(led_timer, led_timer_handler, NULL);

int main(void)
{
	LOG_INF("Hello World! %s", CONFIG_BOARD_TARGET);

	int ret;

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {	
		LOG_ERR("Error %d: failed to configure LED device %s pin %d",
			ret, led.port->name, led.pin);
	}

	k_timer_start(&led_timer, K_MSEC(CONFIG_BLINKY_TIMER_MS), K_MSEC(CONFIG_BLINKY_TIMER_MS));

	return 0;
}
