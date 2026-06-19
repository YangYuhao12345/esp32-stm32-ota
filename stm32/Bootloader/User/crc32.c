#include "crc32.h"
#include "flash_if.h"

uint32_t CRC32_UpdateByte(uint32_t crc, uint8_t data)
{
	uint8_t bit;
	
	crc ^= data;
	
	for(bit = 0; bit < 8; bit++)
	{
		if(crc & 0x00000001)
		{
			crc = (crc >> 1) ^ 0xEDB88320;
		}
		else
		{
			crc = crc >> 1;
		}
	}
	
	return crc;
}

uint32_t CRC32_UpdateBuffer(uint32_t crc, uint8_t *buf, uint32_t len)
{
    uint32_t i;

    for (i = 0; i < len; i++)
    {
        crc = CRC32_UpdateByte(crc, buf[i]);
    }

    return crc;
}

uint32_t CRC32_Final(uint32_t crc)
{
	return crc ^ 0xFFFFFFFF;
}

uint32_t CRC32_CalcFlash(uint32_t addr, uint32_t len)
{
    uint32_t crc = CRC32_INIT_VALUE;
    uint32_t i;
    uint8_t data;

	if (len == 0)
    {
        return 0;
    }

    if ((addr + len - 1) > FLASH_END_ADDR)
    {
        return 0;
    }
	
    for (i = 0; i < len; i++)
    {
        data = *(volatile uint8_t *)(addr + i);
        crc = CRC32_UpdateByte(crc, data);
    }

    return CRC32_Final(crc);
}
