#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Check for correct usage
    if (argc != 2)
    {
        printf("Usage: ./recover image\n");
        return 1;
    }

    // Open the forensic image file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Buffer to hold 512-byte blocks
    BYTE buffer[512];

    // Counter for JPEG files
    int jpeg_count = 0;

    // Pointer for the current output file
    FILE *output = NULL;

    // Read the file block by block
    while (fread(buffer, sizeof(BYTE), 512, file) == 512)
    {
        // Check if this block starts a new JPEG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            // If we were writing to a previous JPEG, close it
            if (output != NULL)
            {
                fclose(output);
            }

            // Create a new JPEG file
            char filename[8];
            sprintf(filename, "%03d.jpg", jpeg_count);
            output = fopen(filename, "w");
            if (output == NULL)
            {
                printf("Could not create output file.\n");
                fclose(file);
                return 1;
            }

            jpeg_count++;
        }

        // If we have an open output file, write the block to it
        if (output != NULL)
        {
            fwrite(buffer, sizeof(BYTE), 512, output);
        }
    }

    // Close any remaining open files
    if (output != NULL)
    {
        fclose(output);
    }
    fclose(file);

    return 0;
}
