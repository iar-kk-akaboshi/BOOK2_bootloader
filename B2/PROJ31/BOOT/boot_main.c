#include <string.h>
#include <intrinsics.h>

__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  VTOR          @ 0xE000ED08;

#pragma section="IMAGE1"

int main( ) {
  void (*fp)(); // function pointer

  // CPU 48MHz Setting
  RCC_CR &= 0xFFFFC7FF;    // Clear HSIDIV
  while(!(( (RCC_CR)>>10 ) & 0x1) );   // CHECK  HSIRDY
  
  // APL image from FLASH to RAM 
  memcpy((void*)0x20000000, (void*)__section_begin("IMAGE1"), __section_size("IMAGE1"));
  
  VTOR = 0x200000000U;
  __set_MSP( *((unsigned int *)0x20000000U ));
  fp = (void(*)(void))*( (unsigned int *)0x20000004U  );
    
  fp();
  
  return 0;
}
