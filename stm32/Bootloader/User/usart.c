#include "stm32f10x.h"                  // Device header
#include "usart.h"

#define RX_BUF_SIZE 128

volatile char rx_buf[RX_BUF_SIZE];
volatile uint8_t rx_index = 0;

void USART1_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 115200;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1, &USART_InitStructure);
	
	USART_Cmd(USART1, ENABLE);
}

void USART1_SendChar(char ch)
{
	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	
	USART_SendData(USART1, (uint16_t)ch);
}

void USART1_SendString(const char *str)
{
	while(*str)
	{
		USART1_SendChar(*str++);
	}
}

uint8_t USART1_GetCharTimeout(char *ch, uint32_t timeout)
{
	while(timeout--)
	{
		if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET)
		{
			*ch = (char)USART_ReceiveData(USART1);
			return 1;
		}
	}
	
	return 0;
}

void USART1_WaitTxComplete(void)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
}

void USART1_SendHex32(uint32_t value)
{
    char hex[9];
    uint8_t i;
    uint8_t temp;

    for (i = 0; i < 8; i++)
    {
        temp = (value >> ((7 - i) * 4)) & 0x0F;

        if (temp < 10)
        {
            hex[i] = temp + '0';
        }
        else
        {
            hex[i] = temp - 10 + 'A';
        }
    }

    hex[8] = '\0';

    USART1_SendString("0x");
    USART1_SendString(hex);
}

void USART1_SendHex8(uint8_t data)
{
    const char hex[] = "0123456789ABCDEF";

    USART1_SendChar(hex[(data >> 4) & 0x0F]);
    USART1_SendChar(hex[data & 0x0F]);
}

void USART1_FlushRx(void)
{
    volatile uint16_t temp;

    while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET)
    {
        temp = USART_ReceiveData(USART1);
        (void)temp;
    }
}
