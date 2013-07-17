#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>


#include <serial_uart_debug.h>

void serial_uart_debug_trace(uint8_t data[], uint32_t size)
{
   uint32_t i;
   if(size == 0)
      return;
   
   for(i = 0; i < size; i++)
   {
      if((i % 10) == 0)
         printf("\n\t\t\t");
      printf("%02X ", data[i]);
   }
   printf("\n\tBlock size is: %d\n", size);	
}
