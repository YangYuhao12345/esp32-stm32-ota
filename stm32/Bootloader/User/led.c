#include "led.h"

static void LED_Delay(volatile uint32_t count)
{
    while (count--)
    {
        __NOP();
    }
}

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOC, &GPIO_InitStructure);

    LED_Off();
}

void LED_On(void)
{
    GPIO_ResetBits(GPIOC, GPIO_Pin_13);
}

void LED_Off(void)
{
    GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

void LED_BlinkTimes(uint8_t times)
{
    uint8_t i;

    for (i = 0; i < times; i++)
    {
        LED_On();
        LED_Delay(200000);

        LED_Off();
        LED_Delay(200000);
    }
}

void LED_FastBlinkLoop(void)
{
    while (1)
    {
        LED_On();
        LED_Delay(100000);

        LED_Off();
        LED_Delay(100000);
    }
}
