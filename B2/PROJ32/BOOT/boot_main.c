#include <string.h>
#include <intrinsics.h>

__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  RCC_IOPENR    @ 0x40021034;
__no_init  volatile unsigned int  GPIOC_MODER   @ 0x50000800;
__no_init  volatile unsigned int  GPIOC_OTYPER  @ 0x50000804;
__no_init  volatile unsigned int  GPIOC_PUPDR   @ 0x5000080C;
__no_init  volatile unsigned int  GPIOC_IDR     @ 0x50000810;
__no_init  volatile unsigned int  VTOR          @ 0xE000ED08;

#pragma section="IMAGE1"
#pragma section="IMAGE2"

int main( ) {
  int tmp;
  void (*fp)(); 

  // USER BUTTON setting for PC13
  RCC_IOPENR  |=0x04;   //  enable GPIOC  clock 
  GPIOC_MODER  &=0xF3FFFFFF;  //PC13  Input mode
  GPIOC_PUPDR = (GPIOC_PUPDR &0xF3FFFFFF) | 0x04000000; //PC13 pull up

  // CPU 48MHz Setting
  RCC_CR &= 0xFFFFC7FF;    // Clear HSIDIV
  while(!(( (RCC_CR)>>10 ) & 0x1) );   // CHECK  HSIRDY
  
  // READ PC13 port
  tmp = GPIOC_IDR &0x2000;
  if ( tmp == 0 ) memcpy((void*)0x20000000, (void*)__section_begin("IMAGE2"),__section_size("IMAGE2"));
  else            memcpy((void*)0x20000000, (void*)__section_begin("IMAGE1"),__section_size("IMAGE1"));

  __set_MSP( *((unsigned int *)0x20000000U ));
  fp = (void(*)(void))*( (unsigned int *)0x20000004U  );
    
  fp();
  
  return 0;
}
