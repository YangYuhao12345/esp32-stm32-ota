//#include "app_flag.h"
//#include "flash_if.h"

////uint8_t AppFlag_IsValid(void)
////{
////	uint32_t flag;
////	
////	flag = *(volatile uint32_t *)APP_FLAG_ADDR;
////	
////	if(flag == APP_VALID_FLAG)
////	{
////		return 1;
////	}
////	
////	return 0;
////}

//uint8_t AppFlag_IsValid(void)
//{
//	uint16_t part1 = *(volatile uint16_t*)APP_FLAG_ADDR;
//	uint16_t part2 = *(volatile uint16_t*)(APP_FLAG_ADDR + 2);
//	
//	if(part1 == 0xA5A5 && part2 == 0x5A5A)
//        return 1;

//    return 0;
//}

//uint8_t AppFlag_Clear(void)
//{
//	if(Flash_ErasePage(APP_FLAG_ADDR) == 0)
//	{
//		return 0;
//	}
//	
//	return 1;
//}

////uint8_t AppFlag_SetValid(void)
////{
////	uint8_t data[4];
////	
////	data[0] = (uint8_t)(APP_VALID_FLAG & 0xFF);
////	data[1] = (uint8_t)(APP_VALID_FLAG >> 8 & 0xFF);
////	data[2] = (uint8_t)(APP_VALID_FLAG >> 16 & 0xFF);
////	data[3] = (uint8_t)(APP_VALID_FLAG >> 24 & 0xFF);
////	
////	if(Flash_WriteData(APP_FLAG_ADDR, data, 4) == 0)
////	{
////		return 0;
////	}
////	
////	return 1;
////}

//uint8_t AppFlag_SetValid(void)
//{
//	FLASH_Status status;
//	
//	FLASH_Unlock();
//	
//	status = FLASH_ProgramHalfWord(APP_FLAG_ADDR, 0xA5A5);
//	if(status != FLASH_COMPLETE) return 0;
//	
//	status = FLASH_ProgramHalfWord(APP_FLAG_ADDR + 2, 0x5A5A);
//	if(status != FLASH_COMPLETE) return 0;
//	
//	FLASH_Lock();
//	
//	return 1;
//}

//uint8_t AppFlag_SetActive(uint32_t app_addr)
//{
//    FLASH_Unlock();

//    FLASH_ErasePage(APP_FLAG_ADDR);

//    if (app_addr == APP_B_ADDR)
//    {
//        FLASH_ProgramHalfWord(APP_FLAG_ADDR, APP_FLAG_B);
//    }
//    else
//    {
//        FLASH_ProgramHalfWord(APP_FLAG_ADDR, APP_FLAG_A);
//    }

//    FLASH_Lock();

//    return 1;
//}

#include "stm32f10x.h"
#include "flash_if.h"
#include "app_flag.h"

uint8_t AppFlag_Get(void)
{
    uint16_t flag;

    flag = *(volatile uint16_t*)APP_FLAG_ADDR;

    if (flag == APP_FLAG_B)
    {
        return 2;
    }

    if (flag == APP_FLAG_A)
    {
        return 1;
    }

    return 1;
}

uint8_t AppFlag_Clear(void)
{
    FLASH_Status status;

    FLASH_Unlock();

    status = FLASH_ErasePage(APP_FLAG_ADDR);

    FLASH_Lock();

    if (status != FLASH_COMPLETE)
    {
        return 0;
    }

    return 1;
}

uint8_t AppFlag_SetActive(uint32_t app_addr)
{
    FLASH_Status status;
    uint16_t flag;

    if (app_addr == APP_B_ADDR)
    {
        flag = APP_FLAG_B;
    }
    else if (app_addr == APP_A_ADDR)
    {
        flag = APP_FLAG_A;
    }
    else
    {
        return 0;
    }

    FLASH_Unlock();

    status = FLASH_ErasePage(APP_FLAG_ADDR);
    if (status != FLASH_COMPLETE)
    {
        FLASH_Lock();
        return 0;
    }

    status = FLASH_ProgramHalfWord(APP_FLAG_ADDR, flag);
    if (status != FLASH_COMPLETE)
    {
        FLASH_Lock();
        return 0;
    }

    FLASH_Lock();

    if (*(volatile uint16_t*)APP_FLAG_ADDR != flag)
    {
        return 0;
    }

    return 1;
}
