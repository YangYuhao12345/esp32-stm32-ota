#include "flash_if.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static uint32_t offset = 0;

#define APP_ADDR 0x08004000   // ?????

void process_line(char *line)
{
    // ================= START =================
    if (strcmp(line, "OTA_START") == 0)
    {
        offset = 0;
        printf("ACK_START\r\n");
        return;
    }

    // ================= PKT =================
    if (strncmp(line, "PKT,", 4) == 0)
    {
        // ?? 1. ??ID
        char *p = line + 4;
        uint32_t id = atoi(p);

        // ?? 2. ??????(????)
        p = strchr(p, ',');
        if (!p) return;
        p++;

        // ?? 3. ?Flash
        Flash_WriteData(APP_ADDR + offset, (uint8_t*)p, 64);

        offset += 64;

        // ?? 4. ?ACK(??)
        printf("ACK,%lu\r\n", id);

        return;
    }

    // ================= END =================
    if (strcmp(line, "OTA_END") == 0)
    {
        printf("CRC OK\r\n");
        return;
    }
}
