

#include <main_test.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <can.h>





void main()
{  engine_started=TRUE;
   speed=30;
   
   can_init();
   start_interface();   
   user_choice();
   if(choice==1)
     {
      Clear_LCD();
      if(!passtest)
       {  
        sprintf(Line1,"WRONG CODE");
        LCD_Line1();
        delay_ms(2000);
       };
      while(!passtest&&choice==1)
           user_choice();
     };
     
    if(choice==1)
     { 
      Clear_LCD();
      sprintf(Line1,"CODE ACCEPTED");
      sprintf(Line2,"READY TO START");
      ready_to_drive = TRUE;
      LCD_Line1();
      delay_ms(100);
      LCD_Line2();
      delay_ms(4000);
     };
     do
     test_driver_belt();
     while(!engine_started&&speed<20);
     Clear_LCD();
     delay_ms(400);
     sprintf(Line1,"DRIVE EASY");
     LCD_Line1();
     while(1)
          belts(engine_started,speed);
}
