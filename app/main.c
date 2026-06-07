#include "stm32f4xx.h"
#include <stdbool.h>
#include "led.h"

int main(void)
{
	led_init();
	led_all_off();

	int led1_duty = 0, led1_inc = 1; // led1_duty和led2_duty分别控制两个LED的亮度，led1_inc和led2_inc分别控制亮度的增减
	int led2_duty = 60, led2_inc = 1;

	while (1)
	{
		for (int t = 0; t < 150; t++)
		{
			for (int i = 0; i < 100; i++) // 同时控制两个LED的亮度
			{
				if (i < led1_duty)
					led_on(1);
				else
					led_off(1);
				if (i < led2_duty)
					led_on(2);
				else
					led_off(2);
			}
		}
		led1_duty += led1_inc; // 增加led1_duty的值，使LED1的亮度逐渐增加
		if (led1_duty >= 100 || led1_duty < 0)
			led1_inc = -led1_inc; // 当led1_duty达到100或小于0时，反转led1_inc的符号，使亮度开始减小或增加
		led2_duty += led2_inc;
		if (led2_duty >= 100 || led2_duty < 0)
			led2_inc = -led2_inc;
	}
}
