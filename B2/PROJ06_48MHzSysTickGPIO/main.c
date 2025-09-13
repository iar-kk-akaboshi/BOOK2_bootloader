__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  RCC_IOPENR    @ 0x40021034;
__no_init  volatile unsigned int  GPIOA_MODER   @ 0x50000000;
__no_init  volatile unsigned int  GPIOA_OTYPER  @ 0x50000004;
__no_init  volatile unsigned int  GPIOA_PUPDR   @ 0x5000000C;
__no_init  volatile unsigned int  GPIOA_ODR     @ 0x50000014;

__no_init volatile unsigned int SYST_CSR @ 0xE000E010;
__no_init volatile unsigned int SYST_RVR @ 0xE000E014;
__no_init volatile unsigned int SYST_CVR @ 0xE000E018;


int systick_count=0;
void SysTick_Handler( void ) {
  if ( systick_count % 2 )  GPIOA_ODR &= 0xFFFFFFDF;
  else                      GPIOA_ODR |= 0x00000020;
  systick_count++;
}


int main()  {
  RCC_CR &= 0xFFFFC7FF;    // Clear HSIDIV
  while(!(( (RCC_CR)>>10 ) & 0x1) );   // CHECK  HSIRDY
  
  
   //  enable GPIOA  clock 
  RCC_IOPENR |=0x01;
   
  ////PA5  setting
  GPIOA_MODER =(GPIOA_MODER &0xFFFFF3FF) | 0x00000400;
  GPIOA_OTYPER &=0xFFFFFFDF; // PA5 push-pull 
  GPIOA_PUPDR &= 0xFFFFF3FF; // No pull-up/down
  
  SYST_RVR = 0xFFFFFF; // Set Reload Value=0xFFFFFF
  SYST_CSR = 0x7;      // start&enable Systick 
  
  while(1) ;
  
  return 0;
}
