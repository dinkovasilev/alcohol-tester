#include <18F4580.h>
#device ADC=10
#use delay(crystal=20000000)
//#use fixed_io(d_outputs=PIN_D2,PIN_D3,PIN_D4,PIN_D5)
////////////////////////////////////////////////////////
//PIC PIN DEFINITIONS
////////////////////////////////////////////////////////
#define isdriver   PIN_A0
#define alcotest   PIN_A1
#define buzzer     PIN_A2
#define B_DRV      PIN_B1
#define B_FP       PIN_B4
#define B_RRP      PIN_B5
#define B_RMP      PIN_B6
#define B_RLP      PIN_B7
#define B_DRV_ON   PIN_C1
#define B_FP_ON    PIN_C2
#define B_RRP_ON   PIN_C3
#define B_RMP_ON   PIN_D0
#define B_RLP_ON   PIN_D1
#define kb_row1    PIN_D2
#define kb_row2    PIN_D3
#define kb_row3    PIN_D4
#define kb_row4    PIN_D5
#define kb_col1    PIN_D6
#define kb_col2    PIN_D7
#define kb_col3    PIN_C5
#define BIT4       PIN_A3
#define BIT5       PIN_A4
#define BIT6       PIN_A5
#define BIT7       PIN_E0
#define RS         PIN_E1
#define RW         PIN_E2
#define EN         PIN_C0
/////////////////////////////////////////////////
//user definitions
#define pass_size 4 //password lenght
/////////////////////////////////////////////////
/////////////////////////////////////////////////
//GLOBALS VARIABLES AND DEFINED TYPES
////////////////////////////////////////////////
//typedef struct {int kg; int promil;} driver;
typedef enum state {HIGH=1,LOW=0};

int1 engine_started=TRUE;
float speed=25;

short ready_to_drive = FALSE;
char* PASS = "1234";
const int MINKG = 40;
const int MAXKG = 100;
long readet_adc;
state ZAETA = LOW;
float driver_kg;
const float MAXALCO = 10;
const float ALCO_OK = 0.5;
float alcohol;

int  kb_row[4]={kb_row1,kb_row2,kb_row3,kb_row4};
int  kb_col[3]={kb_col1,kb_col2,kb_col3};
int buzzer_time=0;
int1 passtest;

int choice=0;
char const KEYS[4][3] = {{'1','2','3'},
                         {'4','5','6'},
                         {'7','8','9'},
                         {'*','0','#'}};
unsigned char Line1[16];
unsigned char Line2[16];
///////////////////////////////////////////
//Functions declarations and prototypes
///////////////////////////////////////////

void LCD_Init ( void ); //init the LCD
void Clear_LCD( void );//Clear the LCD
void LCD_PutChar ( unsigned char ch );//sending character to LCD
void LCD_PutCmd ( unsigned int ch ); //sending command to LCD
void LCD_PulseEnable ( void ); //puls for state changing
void LCD_SetData ( unsigned int ch );//halfbyte of the data /char, command etc/ setting the output pins for low or high 
void LCD_Line1( void );//showing the string Line1 on display
void LCD_Line2( void );//showing the string Line2 on display
int compare(float value,float reference);//compairing two values of type float
float get_ADC(int readet,int reference);//not used reserved...
int1 test_driver_kg(void);//testing of drivers weight and return the result as logical value
int1 test_alcohol();//testing of drivers alcohol with messages of the test stage and return the result as logical value
int1 test_passed(int1 condition);
void start(void);//setting the analog ports and starting the tests
int start_interface(void);//starting LCD init procedure and sending message to user
int1 belts(int1 engine,float speed);//test the belts state in the car and return the driver belt state
char kb_key();//read a key from keyboard and wait until key is pressed .. return the key as input value
char kb_key(int stop);//read a key from keyboard but wait some cycles as parameter
int1 check(char* a,char* b);//compare two strings and return logical value as result
void user_choice(void);//take the user choice by start and rull the program steps
void test_driver_belt();//checks the conditions of the driver belt for switching the sound alarm
void LCD_alco(long alco);//shows the converted values of alcohol


/////////////////////////////////////////////////////////////////////////////
//functions definitions
/////////////////////////////////////////////////////////////////////////////


void LCD_Init ( void  ) 
    { 
    LCD_SetData ( 0x00 ); 
    delay_ms ( 200 ); // wait  Vdd rise
    output_low( RW );
    output_low ( RS );
    LCD_SetData ( 0x03 );   // init with specific nibbles to start 4-bit mode 
    LCD_PulseEnable(); 
    LCD_PulseEnable(); 
    LCD_PulseEnable(); 
    LCD_SetData ( 0x02 );   // set 4-bit interface 
    LCD_PulseEnable();      // send dual nibbles hereafter, MSN first 
    LCD_PutCmd ( 0x28 );    // function set (4-bit,2 lines) 
    LCD_PutCmd ( 0x0C );    // display ON, cursor off, no blink 
    LCD_PutCmd ( 0x01 );    // clear display 
    LCD_PutCmd ( 0x06 );    // entry mode set, increment 
    }
    
void Clear_LCD(void)
    {
    output_low( EN );
    output_low( RS );
    output_low( RW );
    LCD_PutCmd(0x01);
    }
    
void LCD_PutChar ( unsigned char ch ) 
    {  
    output_low( RW );
    output_high ( RS );
    LCD_SetData ( swap ( ch ) );     // send high nibble 
    LCD_PulseEnable(); 
    LCD_SetData ( swap ( ch ) );     // send low nibble 
    LCD_PulseEnable(); 
    output_low ( RS ); 
    }
    
void LCD_PutCmd ( unsigned int ch ) 
    {  
    LCD_SetData ( swap ( ch ) );     // send high nibble 
    LCD_PulseEnable(); 
    LCD_SetData ( swap ( ch ) );     // send low nibble 
    LCD_PulseEnable(); 
    } 
    
void LCD_PulseEnable ( void ) 
    { 
    output_high ( EN ); 
    delay_us ( 10 ); 
    output_low ( EN ); 
    delay_ms ( 5 ); 
    } 

void LCD_SetData ( unsigned int ch ) 
    { 
    output_bit ( BIT4, ch & 0x01 ); 
    output_bit ( BIT5, ch & 0x02 ); 
    output_bit ( BIT6, ch & 0x04 ); 
    output_bit ( BIT7, ch & 0x08 ); 
    } 

void LCD_Line1(void)
    {
    int x;
    output_low( EN );
    output_low( RS );
    output_low( RW );
    LCD_PutCmd(0x80); //Set DDRAM adress to line1
    
    for(x=0;Line1[x]!=0x00;x++)
      {
      LCD_PutChar(Line1[x]);
      } 
    }

void LCD_Line2(void)
    {
    int x;
    output_low( EN );
    output_low( RS );
    output_low( RW );
    LCD_PutCmd(0xC0); //Set DDRAM addres to line2
    for(x=0;Line2[x]!=0x00;x++)
      {
      LCD_PutChar(Line2[x]);
      Line2[x]=0;
      }
    }
    
int compare(float value,float reference)
    { 
      
      if(value>reference)
        return(1);
      if(value<reference)
        return(0);
      if(value==reference)  
        return(2);
    }
    
float get_ADC(int readet,int reference)
     { 
       float resolution = 1023;
       float value;
       value = (float)readet/resolution*reference;
       return (value); 
     }
 
int1 test_driver_kg(void)
     { 
       short candrive = FALSE;
       set_adc_channel(0);
     do
    { 
      readet_adc = read_adc();
      Clear_LCD();
      sprintf(Line1,"Test for human..");
      LCD_Line1();
      delay_ms(2000);
      driver_kg = (float)readet_adc/1023*MAXKG;
      if(driver_kg>0)
        {ZAETA = HIGH;
        Clear_LCD();
        delay_ms(100);
        sprintf(Line1,"Human on seat");       
        LCD_Line1();
        delay_ms(1000);
        };
        switch(ZAETA)
        {
         case HIGH:  Clear_LCD();
                      sprintf(Line1,"Testing weight");
                      LCD_Line1();
                      delay_ms(1000);
                      break;
         case LOW: 
                      Clear_LCD();
                      sprintf(Line1,"Waiting for");
                      sprintf(Line2,"driver..");
                      LCD_Line1();
                      delay_ms(100);
                      LCD_Line2();
                      delay_ms(2000);
                      break;
        }
        delay_ms(1000);
        if(driver_kg<MINKG)
       { sprintf(Line2,"Driver to small ");
        LCD_Line2();
        delay_ms(2000);};
        
        
    } while(driver_kg<MINKG);
      Clear_LCD();
      sprintf(Line1,"Driver OK");
      LCD_Line1();
      delay_ms(2000);
      candrive = TRUE;
      return(candrive);
     }
     
int1 test_alcohol()
    {
     long zero = 512;
     int1 test_state;
     long read0,read1,value=0;
     Clear_LCD();
     delay_ms(100);
     set_adc_channel(1);
     delay_ms(100);
     sprintf(Line1,"CALIBRATING!");
     LCD_Line1();
     do
     {
       read0=read_adc();
       delay_ms(100);
     }while(read0<=zero-50||read0>=zero+50);
     Clear_LCD();
     delay_ms(100);
     sprintf(Line1,"Testing alcohol!");
     LCD_Line1();
     delay_ms(1000);
     read1=read_adc();
     delay_ms(100);   
     
     if(read1>read0)
     value=(read1-read0);
     if(read0>read1&&read0>zero&&read1>zero)
        value=read0-read1; 
     if(read1<=read0&&read1<zero)
        value=0;
         
     alcohol=((float)value/1023)*MAXALCO;//*2;//*2 compensating the offset
     test_state=(read0-read1<50&&read0>=read1||read1-read0<50&&read1>=read0);
     
/////////////////////////////////////////////////////////////
     LCD_alco(value);
/////////////////////////////////////////////////////////////
     switch(compare(alcohol,0.1))
 {    
       case 0:
             return(test_passed(test_state));
             break;

       case 1: 
             int alcoyes;
             alcoyes=compare(alcohol,ALCO_OK);
             switch(alcoyes)
             {
                case 1:
                    Clear_LCD();
                    delay_ms(100);
                    sprintf(Line1,"Alcohol to mutch");
                    LCD_Line1();
                    delay_ms(2000);
                    return(FALSE);
                break;
                case 0:
                    Clear_LCD();
                    delay_ms(100);
                    sprintf(Line1,"Alco test OK");
                    LCD_Line1();
                    delay_ms(2000);
                    return(TRUE);
                break;
                case 2:           
                    Clear_LCD();
                    delay_ms(100);
                    sprintf(Line1,"BE CAREFULL!");
                    LCD_Line1();
                    delay_ms(2000);
                    return(TRUE);
                break;
             }; break;
       default:
          return(test_passed(test_state));
          break;
 }    
    }
 
void start(void)
{
   setup_adc_ports(AN0_TO_AN1);
   setup_adc(ADC_CLOCK_INTERNAL|ADC_TAD_MUL_0);

   short test_A,test_B;
    do
   {test_A=FALSE;
    test_B=FALSE;
    test_A=test_driver_kg();
    test_B=test_alcohol();}
    while(!test_B);
    ready_to_drive = TRUE;
    Clear_LCD();
    sprintf(Line1,"READY TO START");
    LCD_Line1();
    delay_ms(5000);
   
}

int start_interface(void)
    {
    LCD_Init();
    sprintf(Line1,"Interface loaded");
    LCD_Line1();
    delay_ms(2000);
    Clear_LCD();   
    delay_us(100); 
    return 0;
    }   

int1 belts(int1 engine,float speed)
{ 
    int belt_input[5], belt_output[5],i;
    belt_input[0]=B_DRV;
    belt_input[1]=B_FP;
    belt_input[2]=B_RRP;
    belt_input[3]=B_RMP;
    belt_input[4]=B_RLP;
    
    belt_output[0]=B_DRV_ON;
    belt_output[1]=B_FP_ON;
    belt_output[2]=B_RRP_ON;
    belt_output[3]=B_RMP_ON;
    belt_output[4]=B_RLP_ON;
    
 //   while(1)
    if(engine&&speed>20)
    {
       
        for(i=0;i<=4;i++)
        {
         if(input(belt_input[i]))
         {output_high(belt_output[i]);}
         else
         {output_low(belt_output[i]);};
        }
       
    };
    return(input(B_DRV));
}

char kb_key()
{ 
  int i;
  char ch='\0'; 
   do
    for(i=0;i<=3;i++)
     { delay_ms(60);
       output_high(kb_row[i]);
   //    delay_ms(50);
         if(input(kb_col[0]))
           {ch=KEYS[i][0];
           delay_ms(50);}
         if(input(kb_col[1]))
            {ch=KEYS[i][1];
           delay_ms(50);} 
         if(input(kb_col[2]))
            {ch=KEYS[i][2];
            delay_ms(50);}
       // delay_ms(50);    
        output_low(kb_row[i]);
        
      }while(ch=='\0');
     return(ch);
  }
  
char kb_key(int stop)
{ 
  int i,stopcounter=0;
  char ch='\0'; 
   do
    for(i=0;i<=3;i++)
     {   delay_ms(100);
       output_high(kb_row[i]);
      //   delay_ms(6000);
         if(input(kb_col[0]))
           {ch=KEYS[i][0];
           delay_ms(50);}
         if(input(kb_col[1]))
            {ch=KEYS[i][1];
           delay_ms(50);} 
         if(input(kb_col[2]))
            {ch=KEYS[i][2];
            delay_ms(50);}
        output_low(kb_row[i]);
        stopcounter++;    
      }while(ch=='\0'&&stopcounter<stop);
     if(ch=='\0')
     return('0');
     return(ch);
  }  
  
void user_choice(void)
    {
     int i;
     char readet;
     Clear_LCD();
     sprintf(Line1,"Entering Pass");
     sprintf(Line2,"1-Y, 0-N or WAIT");
     LCD_Line1();
     delay_ms(100);
     LCD_Line2();
     readet=kb_key(30);
     switch(readet)
     {
      case '0':
             choice=0;
             start();
             break;
             
      case '1': 
              choice=1;
              char t[5];
              delay_ms(100);
              Clear_LCD();
              sprintf(Line1,"ENTER");
              sprintf(Line2,"SERVICE CODE");
              LCD_Line1();
              delay_ms(100);
              LCD_Line2();
              delay_ms(100);     
              for(i=0;i<pass_size;i++)
              {t[i]=kb_key();delay_ms(35); };
              t[i]='\0';
              Clear_LCD();
              delay_ms(100);
              sprintf(Line1,t);
              LCD_Line1();
              delay_ms(2000);
              passtest=check(t,PASS);
             break;            
      default: choice=0; start();break;
             
     };

    }

int1 check(char* a,char* b)
{    
      int i,match=0;
      for(i=0;b[i]!='\0';i++)
       { if(a[i]==b[i])
         match++;};
         if(match==i)
         return(TRUE);
         else
         return(FALSE);
}

void test_driver_belt()
{
 int1 bdrv_test;
     if(choice==0)
     { buzzer_time=0;
      while(engine_started&&speed>20&&buzzer_time<=10)
       { 
         bdrv_test=belts(engine_started,speed);
         if(bdrv_test)
          {
            output_high(buzzer);
            Clear_LCD();
            sprintf(Line1,"Driver belt");
            sprintf(Line2,"recommendet");
            delay_ms(100);
            LCD_Line1();
            delay_ms(100);
            LCD_Line2();     
            delay_ms(1000);
          }
            buzzer_time++;   
            if(buzzer_time>10)
         { output_low(buzzer); };
         delay_ms(100);
       };
    };
}

int1 test_passed(int1 condition)
{
        if(condition)
           {   
               Clear_LCD();
               delay_ms(100);
               sprintf(Line1,"Alco NOT PASST");
               LCD_Line1();
               delay_ms(2000);
               return(FALSE);
            };
           Clear_LCD();
           delay_ms(100);
           sprintf(Line1,"Alco test OK");
           LCD_Line1();
           delay_ms(2000);
           return(TRUE);
}

void LCD_alco(long alco)
{
     Clear_LCD();
     delay_ms(100);
/////////////////////////////////////////////////////////////////
//     sprintf(Line1,"ALCO :%lu",alco); //test parameter
//     LCD_line1();
//     delay_ms(2000);
 ///////////////////////////////////////////////////////////////// 
     long v1000,v100,v10,v1,v;
     float temp;
     temp = ((float)alco)*1000*MAXALCO/1023;
     v = (long)temp;
     
     if(v>=1000)
     {
      v1000=v/1000;
      v100=v-v1000*1000;
      v100=v100/100;
      Clear_LCD();
      sprintf(Line1,"Alcohol %lu.%lu",v1000,v100);
      LCD_Line1();
      delay_ms(2000);
     };
     
     if(v>=100&&v<1000)
     {
      v100=v/100;
      v10=v-v100*100;
      v10=v10/10;
     Clear_LCD();
     sprintf(Line1,"Alcohol 0.%lu%lu",v100,v10);
     LCD_Line1();
     delay_ms(2000);
     };
     
     if(v>=10&&v<100)
    {
     v1=v/10;
     Clear_LCD();
     sprintf(Line1,"Alcohol 0.0%lu",v1);
     LCD_Line1();
     delay_ms(5000);
    }; 
       
     if(v>=0&&v<10)
    {
     v1=v/10;
     Clear_LCD();
     sprintf(Line1,"Alcohol 0.00");
     LCD_Line1();
     delay_ms(5000);
    }; 
}

