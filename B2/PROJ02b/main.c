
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
  //  enable GPIOA  clock 
  RCC_IOPENR |=0x01;
  
  // P6 setting
  GPIOA_MODER =(GPIOA_MODER &0xFFFFCFFF) | 0x00001000;  // PA6 output
  GPIOA_OTYPER &=0xFFFFFFBF; // PA6 push-pull 
  GPIOA_PUPDR &= 0xFFFFFCFF; // No pull-up/down
  
  while(1) {
    GPIOA_ODR &= 0xFFFFFFBF;
    delay();   
    GPIOA_ODR |= 0x00000040;
    delay();          
  }
  
  return 0;
}
