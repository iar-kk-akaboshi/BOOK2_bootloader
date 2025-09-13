#include <stdio.h>
#include <stdlib.h>


void error_exit(char *s) {
  printf("error: %s\n",s);
  exit(1);
}

int main()
{
   FILE *fp;
   FILE *fp2;
   int ch;
   int num=0;
   
   fp = fopen("P21.bin", "rb");
   if ( fp == NULL ) { error_exit("file cannot open");} 
   fp2 = fopen("P21.ttl","w");
   if ( fp2 == NULL ) { error_exit("file cannot open");} 
   
   while( ( ch=fgetc(fp )) != EOF  ) {
     fprintf(fp2,"; data-%5d \n", num);
     fprintf(fp2,"send  $%x \n",ch); 
     if ( (num % 8) ==7  ) {
       fprintf(fp2," mpause 1 \n");
     }
     num++;
     
   }
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 
    fprintf(fp2,"send  $FF \n"); 

   fclose(fp);
   fclose(fp2);
  
  return 0;
}
