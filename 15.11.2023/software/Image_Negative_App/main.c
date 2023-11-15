#include <stdio.h>
#include <stdlib.h>

#include "altera_avalon_sgdma.h"
#include "altera_avalon_sgdma_regs.h"
#include "altera_avalon_sgdma_descriptor.h"
#include "alt_types.h"
#include "system.h"
#include "sys/alt_cache.h"

#define IMAGE_WIDTH 128
#define IMAGE_HEIGHT 128

#define MAX_NUMBER_OF_DATA_TRANSFERS IMAGE_WIDTH*IMAGE_HEIGHT
#define NUMBER_OF_DATA_TRANSFERS 100

void m2m_callback_function(void * context)
{
	alt_u16 *m2m_done = (alt_u16*) context;
	(*m2m_done)++;  /* main will be polling for this value being 1 */
}
int main()
{

	/* Open a SG-DMA for MM-->MM  */
	alt_sgdma_dev * sgdma_m2m = alt_avalon_sgdma_open("/dev/sgdma_m2m");

	alt_sgdma_descriptor *m2m_desc, *m2m_desc_copy;


	volatile alt_u16 m2m_done = 0;

	alt_u32 return_code;

	alt_16 ** result_buffers;
	alt_8 ** data_buffers;
	alt_u16 * buffer_lengths;

	alt_u32 i, transfer_iteration;

/**************************************************************
	* Making sure the SG-DMAs were opened correctly            *
	************************************************************/
	if(sgdma_m2m == NULL)
	{
	printf("Could not open the m2m SG-DMA\n");
	return 1;
	}
/**************************************************************/
	FILE *fp;

	unsigned char *input_image, *output_image;
//	int i, j;

	unsigned int width = IMAGE_WIDTH;
	unsigned int height = IMAGE_HEIGHT;

//	unsigned int tl_x, tl_y, br_x, br_y, roi_width, roi_height;
//
//	/*Coordinates of top-left and bottom-right corner of the target block*/
//	tl_x = 32; br_x = 96;
//	tl_y = 32; br_y = 96;

	/*Width and height of the target block*/
//	roi_height = br_x - tl_x + 1;
//	roi_width = br_y - tl_y + 1;

	printf("Hello from Nios II!\n");

	/*Allocate memory space for input and ouput image buffers*/
	input_image = (unsigned char*) malloc(width*height);
	output_image = (unsigned char*) malloc(width*height);

	/*Open input file and read image into input buffer*/
	fp = fopen("/mnt/host/lena128.bin", "rb");
	fread(input_image, 1, width*height, fp);
	fclose(fp);

    printf("\nReading input done\n");

//	/*Processing loop*/
//	for (i = 0; i< height; i++)
//	{
//		for (j = 0; j< width; j++)
//		{
//			/*Invert pixel if it is in the target block, else just copy unchanged value*/
//			if (i>= tl_x && i < br_x && j >= tl_y && j < br_y )
//				output_image[i*width + j] = 255 - input_image[i*width + j];
//			else
//				output_image[i*width + j] = input_image[i*width + j];
//
//		}
//	}
    output_image = input_image;
	printf("\nProcessing done\n");

	/*Open output file and write result from output buffer to the output file*/
	fp = fopen("/mnt/host/lena128_neg.bin", "wb");
	fwrite(output_image, 1, width*height, fp);
	fclose(fp);

	printf("\nWriting output done\n");

	/*Clean memory*/
	free(input_image);
	free(output_image);

	printf("\nFinished\n");

	return 0;
}
