#include "stm32f10x.h"                  // Device header

#define APP_ADDR    0x08004000

static void Delay(volatile uint32_t count)
{
    while (count--)
    {
        __NOP();
    }
}

static void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

int main(void)
{
    SCB->VTOR = APP_ADDR;

    LED_Init();

    while (1)
    {
        GPIO_ResetBits(GPIOC, GPIO_Pin_13);
        Delay(100000);

        GPIO_SetBits(GPIOC, GPIO_Pin_13);
        Delay(100000);
    }
}
