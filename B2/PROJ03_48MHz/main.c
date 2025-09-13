__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  RCC_IOPENR    @ 0x40021034;
__no_init  volatile unsigned int  GPIOA_MODER   @ 0x50000000;
__no_init  volatile unsigned int  GPIOA_OTYPER  @ 0x50000004;
__no_init  volatile unsigned int  GPIOA_PUPDR   @ 0x5000000C;
__no_init  volatile unsigned int  GPIOA_ODR     @ 0x50000014;


void delay() {
  volatile int i;
  for (i=0;i<1000000;i++);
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
  
  while(1) {
      GPIOA_ODR &= 0xFFFFFFDF;
      delay();
      GPIOA_ODR |= 0x00000020;
      delay();          
  }
  
  return 0;
}
