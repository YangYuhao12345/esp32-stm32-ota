#include "flash_if.h"
#include <stdio.h>

static uint8_t Flash_IsWritableRange(uint32_t addr, uint32_t len)
{
    uint32_t end_addr;

    if (len == 0)
    {
        return 0;
    }

    end_addr = addr + len - 1;

    if ((addr >= APP_A_ADDR) && (end_addr <= APP_A_END_ADDR))
    {
        return 1;
    }

    if ((addr >= APP_B_ADDR) && (end_addr <= APP_B_END_ADDR))
    {
        return 1;
    }

    if ((addr >= FLASH_PARAM_ADDR) && (end_addr <= FLASH_END_ADDR))
    {
        return 1;
    }

    return 0;
}

uint8_t Flash_ErasePage(uint32_t page_addr)
{
    FLASH_Status status;

    if ((page_addr < APP_A_ADDR) || (page_addr > FLASH_END_ADDR))
        return 0;

    if ((page_addr % FLASH_PAGE_SIZE) != 0)
        return 0;

    FLASH_Unlock();

    FLASH_ClearFlag(FLASH_FLAG_EOP |
                    FLASH_FLAG_PGERR |
                    FLASH_FLAG_WRPRTERR);

    while (FLASH_GetFlagStatus(FLASH_FLAG_BSY) == SET);

    status = FLASH_ErasePage(page_addr);

    FLASH_Lock();

    return (status == FLASH_COMPLETE);
}

uint8_t Flash_WriteHalfWord(uint32_t addr, uint16_t data)
{
    FLASH_Status status;

    if ((addr & 0x1U) != 0)
    {
        return 0;
    }

    if (Flash_IsWritableRange(addr, 2) == 0)
    {
        return 0;
    }

    FLASH_Unlock();

    FLASH_ClearFlag(FLASH_FLAG_EOP |
                    FLASH_FLAG_PGERR |
                    FLASH_FLAG_WRPRTERR);

    status = FLASH_ProgramHalfWord(addr, data);

    FLASH_Lock();

    if (status == FLASH_COMPLETE)
    {
        return 1;
    }

    return 0;
}

uint8_t Flash_WriteData(uint32_t addr, uint8_t *data, uint32_t len)
{
    uint32_t i;
    uint16_t half_word;

    if (data == NULL || len == 0)
        return 0;

    if ((addr & 0x1U) != 0)
        return 0;

    if (Flash_IsWritableRange(addr, len) == 0)
        return 0;

    FLASH_Unlock();

    FLASH_ClearFlag(FLASH_FLAG_EOP |
                    FLASH_FLAG_PGERR |
                    FLASH_FLAG_WRPRTERR);

    for (i = 0; i < len; i += 2)
    {
        while (FLASH_GetFlagStatus(FLASH_FLAG_BSY) == SET);

        if ((i + 1) < len)
        {
            half_word = (uint16_t)data[i] |
                       ((uint16_t)data[i + 1] << 8);
        }
        else
        {
            half_word = (uint16_t)data[i] | 0xFF00;
        }

        if (FLASH_ProgramHalfWord(addr + i, half_word) != FLASH_COMPLETE)
        {
            FLASH_Lock();
            return 0;
        }
    }

    FLASH_Lock();

    return 1;
}

uint8_t Flash_ReadData(uint32_t addr, uint8_t *data, uint32_t len)
{
    uint32_t i;
    uint32_t end_addr;

    if (data == 0)
    {
        return 0;
    }

    if (len == 0)
    {
        return 0;
    }

    end_addr = addr + len - 1;

    if (addr < APP_A_ADDR)
    {
        return 0;
    }

    if (end_addr > FLASH_END_ADDR)
    {
        return 0;
    }

    for (i = 0; i < len; i++)
    {
        data[i] = *(volatile uint8_t *)(addr + i);
    }

    return 1;
}
