#include <pic.h>
__CONFIG(0x3F3A);
#define _XTAL_FREQ 20000000
#define RS RC0
#define EN RC1
#define motor RC2
#define r1 RD0
#define r2 RD1
#define r3 RD2
#define r4 RD3
#define c1 RD4
#define c2 RD5
#define c3 RD6

void lcd_cmd(unsigned char);
void lcd_dat(unsigned char);
void lcd_init(void);
void lcd_string(const char *);
void timer(){
    unsigned char count = 0;
    while(count < 6)          
    {
        TMR1H = 0x0B;
        TMR1L = 0xDC;         
         T1CON = 0x31;        
        TMR1IF = 0;           
        while(TMR1IF == 0); 
        TMR1IF = 0;
        T1CON = 0x00;       
        count++;
    }
}
char password[5] = "1234";   
char input[5];
unsigned char count = 0;

void main()
{
    TRISB = 0x00;   
    TRISC = 0x00;   
    TRISD = 0x70;   
    PORTC = 0x00;
    PORTD = 0x00;
    motor = 0;     
    lcd_init();
    lcd_string("ENTER PASSWORD");
    lcd_cmd(0xC0);

    while(1)
    {
        r1=1; r2=0; r3=0; r4=0;
        if(c1==1){ lcd_dat('1'); input[count++]='1'; while(c1==1); }
        if(c2==1){ lcd_dat('2'); input[count++]='2'; while(c2==1); }
        if(c3==1){ lcd_dat('3'); input[count++]='3'; while(c3==1); }
        r1=0; r2=1; r3=0; r4=0;
        if(c1==1){ lcd_dat('4'); input[count++]='4'; while(c1==1); }
        if(count == 4)
        {
            input[4] = '\0';   

            lcd_cmd(0x01);     
            __delay_ms(5);

            if( (input[0]==password[0]) &&
                (input[1]==password[1]) &&
                (input[2]==password[2]) &&
                (input[3]==password[3]) )
            {
                lcd_string("PASSWORD OK");
                motor = 1;     
		timer();
		motor = 0;
            }
            else
            {
                lcd_string("WRONG PASSWORD");
                motor = 0;     
            }

            __delay_ms(1000);
            lcd_cmd(0x01);
            lcd_string("ENTER PASSWORD");
            lcd_cmd(0xC0);

            count = 0; 
        }
    }
}

void lcd_init()
{
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    __delay_ms(2);
}

void lcd_cmd(unsigned char cmd)
{
    PORTB = cmd;
    RS = 0;
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

void lcd_dat(unsigned char x)
{
    PORTB = x;
    RS = 1;
    EN = 1;
    __delay_ms(2);
    EN = 0;
}

void lcd_string(const char *str)
{
    while(*str)
        lcd_dat(*str++);
}
