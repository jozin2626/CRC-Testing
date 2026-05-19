#include <stdio.h>
#include <stdint.h>
#include <string.h>

// global lookup table to store CRC-32 values
uint32_t crc32_table[256];


/*
 * initialize CRC lookup table
 * utilize standard IEEE 802.3 polynomial: 0xEDB88320
 */
void init_crc32_table(void)
{
    uint32_t polynomial = 0xEDB88320;
    for (uint32_t i = 0; i < 256; i++)
    {
        uint32_t crc = i;
        for (int j = 0; j < 8; j++)
        {
            if (crc & 1)
            {
                crc = (crc >> 1) ^ polynomial;
            }
            else
            {
                crc >>= 1;
            }
        }
        crc32_table[i] = crc;
    }
}

/*
 * calculate CRC-32 checksum of data buffer
 *
 */
uint32_t calculate_crc32(const uint8_t *data, size_t length)
{
    // standard CRC-32 initializes all bits set to 1
    uint32_t crc = 0xFFFFFFFF;

    for (size_t i = 0; i < length; i++)
    {
        uint32_t lookup_idx = (crc ^ data[i]) & 0xFF;
        crc = (crc >> 8) ^ crc32_table[lookup_idx];
    }

    // invert final result
    return crc ^ 0xFFFFFFFF;
}

int main(void)
{
    // initialize lookup table
    init_crc32_table();
    
    // define sample data to check
    const char *message = "my name jeff";
    size_t message_len = strlen(message);

    // compute CRC-32 checksum
    uint32_t crc_result = calculate_crc32((const uint8_t *)message, message_len);

    // print results
    printf("Data: \"%s\"\n", message);
    printf("CRC-32 Checksum: 0x%08X\n", crc_result);

    return 0;
}

