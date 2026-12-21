#include <stdio.h>


//FIND THE LED PIN (PA5)
// PIN 21
//1-FIND THE MAIN CLOCK REGISTER TO TURN IT ON
                  //RCC_CR = 0x40023800 OFFSET = 0X00, 
									// ADDRESS = Ox40023800
									//VALUE = 0x00000001
									
									
//2-FIND THE GPIOA CLOCK REGISTER TO TURN IT ON
                 // 0X40023800 + OFFSET = 0x30
								 //RCC_AHB1ENR = 0x40023830
								 //VALUE = 0x00000001
								 
								 
//3-CONFIGURE THE LED PIN AS OUTPUT PORT
                 // offset = 0x00..............PIN 10 11 out of 32
								 //ADDRESS = 0x40020000
								 //VALUE= 0000 0000 0000 0000 0000 0100 0000 0000
								 //VALUE = 0x00000400
								 
								 
//4-CONFIGURE THE OUTPUT TYPE (PUSH PULL) FOR OUTPUT PIN THROUGH GPIOA
                 //GPIOA_OTYPER= 0X04, VALUE= 6 BIT 0
								 //ADDRESS= 0x40020004
								 //VALUE = 0x0000
								  
								 
//5-FIND THE SPEED REGISTER TO SET SPEED FOR OUTPUT PIN
								// GPIOA_SPEEDR= 0X08, 10 11 PIN 00, TOTAL 32
								// ADDRESS = 0x40020008
								//VALUE= 0x00000000
								
								
								 
//6-FIND DATA REGISTER TO WRITE DATA TO OUTPUT PIN
                 // GPIOA_ODR = 0X14, 16 BITS
								 // ADDRESS = 0x40020014
								 //VALUE= 0x0020


void delay(long delay)
{
	while(delay--);
}
	

int main()
{
	//ASSIGN POINTERS TO ALL THESE LOCATIONS
	
	unsigned int *main_clock = (unsigned int *) 0x40023800;
	
	unsigned int *gpioa_clock = (unsigned int *) 0x40023830;
	
	unsigned int *port_mode = (unsigned int *) 0x40020000;
	
	unsigned int *output_type = (unsigned int *) 0x40020004;
	
	unsigned int *output_speed = (unsigned int *) 0x40020008;
	
	unsigned int *output_data = (unsigned int *) 0x40020014;
	
	
	//assign values using pointers
	
	*main_clock = *main_clock | (1<<0);
	
	*gpioa_clock = *gpioa_clock | (1<<0);
	
	*port_mode = *port_mode | (1<<10);
	
	*output_type = 0x0000;
	
	*output_speed = 0x00000000;

	// put data in data register in while loop
	while(1)
	{
		*output_data = *output_data | (1<<5);
		delay(500000); delay(500000);
		*output_data = *output_data & ~(1<<5);
		delay(500000); delay(500000);
	}
		

}