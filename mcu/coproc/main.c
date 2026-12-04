
/** ---------------------------------------------------------------------------
 * 
 * MSP430FR2310 coprocessor main file
 * 
 * created by rdupu13
 * 
 * @file main.c
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------

// hardware
#include <msp430fr2310.h>


//-----------------------------------------------------------------------------
//  GLOBAL VARIABLES
//-----------------------------------------------------------------------------

#define INIT_MODE 1 // TODO: let master MCU toggle over I2C

// I2C SLAVE ADDRESS ==================
#define SLAVE_ADDR 0x48
// ====================================

#define DELAY_LOOP_CYC 80
// ------------------------------------
#define INIT_EEP_PERIOD_MS  1000
#define HEARTBEAT_MS        1000
#define SCAN_SPEED_MS       10
// ------------------------------------

unsigned char mode = INIT_MODE;

unsigned char row;
volatile unsigned char col;

volatile unsigned char pressed = 0;

// dial pad layout!!
volatile char row3[] = {'1', '2', '3'};
volatile char row2[] = {'4', '5', '6'};
volatile char row1[] = {'7', '8', '9'};
volatile char row0[] = {'*', '0', '#'};

char cur_char;


//-----------------------------------------------------------------------------
//  FUNCTIONS
//-----------------------------------------------------------------------------

void init(void);
void set_row(unsigned char r);
void eep(unsigned int delay);

/**
 * @brief main for coprocessor
 * 
 * @return never!
 */
int main(void)
{
    init();
    while (1)
    {
        // mode 0: idley blink heartbeat led:
        switch (mode)
        {
        case 0:
            eep(HEARTBEAT_MS);
            P1OUT ^= BIT0; // toggle heartbeat led
        break;

        // mode 1: cycle through keypad rows:
        case 1:
            while (pressed == 1) {}
            P1OUT |= BIT0; // switch heartbeat led to indicate user input
            for (int i = 0; i < 4; i++) {
                set_row(i);
                eep(SCAN_SPEED_MS);
                if (pressed) { break; }
            }
            eep(SCAN_SPEED_MS);
        break;
        }
        
    } // halt / loop forever
    return 0;
    // ----------------------------------------------------
}

/**
 * @brief 
 * 
 * @param 
 * 
 * @return 
 */
void init(void)
{
    WDTCTL = WDTPW | WDTHOLD; // stop watchdog timer
    
    // PORT ASSIGNMENTS -----------------------------------
    // heartbeat led
    P1DIR |= (BIT0 | BIT1);

    // interrupt signal
    P1OUT |= (BIT0 | BIT1);

    // row outputs
    P1DIR |= (BIT4 | BIT5 | BIT6 | BIT7);
    P1OUT &= ~(BIT4 | BIT5 | BIT6 | BIT7);
    row = 0;

    // column inputs
    P2DIR &= ~(BIT0 | BIT6 | BIT7); // inputs
    P2REN |= (BIT0 | BIT6 | BIT7); // enable resistor
    P2OUT &= ~(BIT0 | BIT6 | BIT7); // pull-down resistor
    P2IES &= ~(BIT0 | BIT6 | BIT7); // rising-edge interrupts
    P2IE |= (BIT0 | BIT6 | BIT7); // enable interrupts
    col = 0;
    // ----------------------------------------------------
    
    PM5CTL0 &= ~LOCKLPM5; // turn off low-power mode

    eep(INIT_EEP_PERIOD_MS);
    P1OUT &= ~BIT0;

    mode = INIT_MODE;
    cur_char = '\0';

    // TIMER ----------------------------------------------
    TB0CTL |= TBCLR;            // clear timer and dividers
    TB0CTL &= ~MC;              // stop timer
    
    // set up 260 ms button press timer
    TB0CTL |= CNTL__16;         // count length = 16 (65536)
    TB0CTL |= TBSSEL__SMCLK;    // source clk = 1 MHz
    TB0CTL |= ID__4;            // div = 4
    
    TB0CTL &= ~TBIFG;           // clear interrupt flag
    TB0CTL &= ~TBIE;            // disable interrupts
    // ----------------------------------------------------

    // I2C ------------------------------------------------
    P1SEL1 |= (BIT2 | BIT3);            // sda & scl
    
    // i2c slave with 1 "register"
    UCB0CTLW0 |= UCSWRST;               // 
    UCB0CTLW0 |= (UCMODE_3 | UCSYNC);   // 
    UCB0I2COA0 = UCOAEN | SLAVE_ADDR;   // 
    UCB0CTLW0 &= ~UCSWRST;              // 

    UCB0IE &= ~(UCRXIFG0 | UCTXIFG0);   // 
    UCB0IE |= UCRXIE0 | UCTXIE0;        // 
    // ----------------------------------------------------

    // globally enable interrupts
    __asm__ __volatile__("nop");
    __asm__ __volatile__("eint" ::: "memory");
    __asm__ __volatile__("nop");
}

/**
 * @brief 
 * 
 * @param 
 * 
 * @return 
 */
void set_row(unsigned char r)
{
    P1OUT &= ~BIT7;
    P1OUT &= ~BIT4;
    P1OUT &= ~BIT5;
    P1OUT &= ~BIT6;
    
    row = r;

    switch (r)
    {
        case 0: P1OUT |= BIT7; break;
        case 1: P1OUT |= BIT4; break;
        case 2: P1OUT |= BIT5; break;
        case 3: P1OUT |= BIT6; break;
        default: break;
    }
}

/**
 * @brief take a gort nap
 * 
 * @param delay duration of eep in ms
 * 
 * @return none
 */
void eep(unsigned int delay)
{
    volatile unsigned int i;
    volatile unsigned int j;
    for (i = 0; i < delay; i++) {
        for (j = 0; j < DELAY_LOOP_CYC; j++) {} // ~1 ms delay loop
    }
}

//-----------------------------------------------------------------------------
//  INTERRUPT SERVICE ROUTINES
//-----------------------------------------------------------------------------

// button press
void __attribute__((interrupt(PORT2_VECTOR))) isr_port(void)
{
    // set column based on input received 
    // clear port interrupt flag
    switch(P2IV)
    {
        case 0x0E: col = 0; break;
        case 0x10: col = 1; break;
        case 0x02: col = 2; break;
        default: break;
    }
    
    // turn off heartbeat led
    P1OUT &= ~BIT0;
    // start timer for heartbeat led to be off
    TB0CTL |= MC__CONTINOUS;
    TB0CTL &= ~TBIFG;
    TB0CTL |= TBIE;

    // set current character
    switch (row) {
        case 0: cur_char = row0[col]; break;
        case 1: cur_char = row1[col]; break;
        case 2: cur_char = row2[col]; break;
        case 3: cur_char = row3[col]; break;
        default: break;
    }

    // send press signal
    P1OUT &= ~BIT1;
    pressed = 1;
}

// button press time period
void __attribute__((interrupt(TIMER0_B1_VECTOR))) isr_tb0_overflow(void)
{
    TB0CTL &= ~TBIFG;   // clear interrupt flag
    TB0CTL &= ~TBIE;    // disable interrupts
    TB0CTL |= TBCLR;    // clear timer and dividers
    TB0CTL &= ~MC;      // stop timer
    
    P1OUT |= BIT0;      // turn heartbeat led back on
    P1OUT |= BIT1;      // reset pressed signal
    pressed = 0;
}

// i2c command received
void __attribute__((interrupt(EUSCI_B0_VECTOR))) isr_eusci_b0(void)
{
    switch(UCB0IV)
    {
        case USCI_I2C_UCRXIFG0:
            break;
        
        case USCI_I2C_UCTXIFG0:
            UCB0TXBUF = cur_char;
            break;
        
        default: break;
    }
}
//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
