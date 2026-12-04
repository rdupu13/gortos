/** ---------------------------------------------------------------------------
 * 
 * GORTOS
 * dial driver
 * 
 * created by rdupu13
 * 
 * @file dial.c
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------

#include "devices/dial.h"

// hardware
#include "hw/pfc.h"

// drivers
#include "drivers/i2c.h"

//-----------------------------------------------------------------------------
//  GLOBAL VARIABLES
//-----------------------------------------------------------------------------

unsigned char dial_pressed;

char dial_buf[DIAL_BUF_LEN + 1];
char *dial_buf_ptr = dial_buf;


//-----------------------------------------------------------------------------
//  FUNCTIONS
//-----------------------------------------------------------------------------

/**
 * @brief initialize dial
 * 
 * @return none
 */
void dial_init(void)
{
    DIAL_PRESS_DIR &= ~DIAL_PRESS_PIN; // set as input
    DIAL_PRESS_REN &= ~DIAL_PRESS_PIN; // enable resistor
    DIAL_PRESS_IES |=  DIAL_PRESS_PIN; // falling-edge interrupts
    DIAL_PRESS_IFG &=  DIAL_PRESS_PIN; // clear interrupt flag
    DIAL_PRESS_IE  |=  DIAL_PRESS_PIN; // disable interrupts

    dial_pressed = 0;
    dial_off();
}

/**
 * 
 */
void dial_on(void)
{
    // TODO: send i2c cmd set mode = 1
}

/**
 * 
 */
void dial_off(void)
{
    // TODO: send i2c cmd set mode = 0
}

/**
 * @brief 
 * 
 * @param 
 * 
 * @return 
 */
char *dial_read(void)
{
    char dial_char = 'x';

    // TODO: AHHHHHHHHHHH
    //i2c_read(
    //    &dial_char,
    //    1,
    //    DIAL_SLAVE_ADDR,
    //    0
    //);

    dial_pressed = 0;

    *dial_buf_ptr++ = dial_char;
    *dial_buf_ptr = '\0';
    
    if (dial_buf_ptr >= (dial_buf + DIAL_BUF_LEN)) {
        dial_buf_ptr = dial_buf;
    }
    
    return dial_buf;
}

//-----------------------------------------------------------------------------
// INTERRUPT SERVICE ROUTINES
//-----------------------------------------------------------------------------

// dial keypad button pressed
void __attribute__((interrupt(DIAL_PRESS_VECTOR))) isr_dial(void)
{
    switch (DIAL_PRESS_IV)
    {
        case DIAL_PRESS_IV_VAL: dial_pressed = 1; break;
        default: break;
    }
}

//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
