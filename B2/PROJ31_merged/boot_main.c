#include <string.h>
#include <intrinsics.h>

__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  VTOR          @ 0xE000ED08;

#include <stdlib.h>
#pragma section="Region$$RAM_INIT" const _DLIB_ELF_INIT_TABLE_MEMORY

int main( ) {
  void (*fp)(); // function pointer

  // CPU 48MHz Setting
  RCC_CR &= 0xFFFFC7FF;    // Clear HSIDIV
  while(!(( (RCC_CR)>>10 ) & 0x1) );   // CHECK  HSIRDY
  
  // APL image from FLASH to RAM 
  IAR_TABLE_INIT(__section_begin("Region$$RAM_INIT"), __section_end("Region$$RAM_INIT"));
  
  VTOR = 0x200000000U;
  __set_MSP( *((unsigned int *)0x20000000U ));
  fp = (void(*)(void))*( (unsigned int *)0x20000004U  );
    
  fp();
  
  return 0;
}
