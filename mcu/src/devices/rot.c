/** ---------------------------------------------------------------------------
 * 
 * GORTOS
 * rotary encoder driver
 * 
 * created by rdupu13
 * 
 * @file rot.c
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------

#include "devices/rot.h"

// kernel
#include "kernel/gsys.h"

// hardware
#include "hw/pfc.h"


//-----------------------------------------------------------------------------
//  GLOBAL VARIABLES
//-----------------------------------------------------------------------------

unsigned char rot_val;
unsigned char rot_cyc;
unsigned char rot_range;


//-----------------------------------------------------------------------------
//  FUNCTIONS
//-----------------------------------------------------------------------------

void rot_cw(void);
void rot_ccw(void);

/**
 * @brief initialize rotary encoder
 * 
 * @return none
 */
void rot_init(void)
{
    // initialize rotary encoder input a ------------------
    ROTA_DIR &= ~ROTA_PIN; // set as input
    ROTA_REN |=  ROTA_PIN; // enable resistor
    ROTA_OUT |=  ROTA_PIN; // pull-up resistor
    ROTA_IES |=  ROTA_PIN; // falling-edge interrupts
    ROTA_IFG &= ~ROTA_PIN; // clear interrupt flag
    ROTA_IE  |=  ROTA_PIN; // enable interrupts
    // ----------------------------------------------------

    // initialize rotary encoder input b ------------------
    ROTB_DIR &= ~ROTB_PIN; // set as input
    ROTB_REN |=  ROTB_PIN; // enable resistor
    ROTB_OUT |=  ROTB_PIN; // pull-up resistor
    // ----------------------------------------------------

    // initialize rotary encoder switch -------------------
    ROTSW_DIR &= ~ROTSW_PIN; // set as input
    ROTSW_REN |=  ROTSW_PIN; // enable resistor
    ROTSW_OUT |=  ROTSW_PIN; // pull-up resistor
    ROTSW_IES |=  ROTSW_PIN; // falling-edge interrupts
    ROTSW_IFG &= ~ROTSW_PIN; // clear interrupt flag
    ROTSW_IE  |=  ROTSW_PIN; // enable interrupts
    // ----------------------------------------------------

    rot_set(0, 12);
}

/**
 * @brief 
 * 
 * @return none
 */
void rot_set(
    unsigned char cyc,
    unsigned char range
) {
    rot_val = 0;
    rot_cyc = cyc;
    rot_range = range;
}

/**
 * @brief 
 * 
 * @return none
 */
void rot_cw(void)
{
    rot_val++;
    if (rot_cyc)
    {
        if (rot_val > (rot_range - 1)) {
            rot_val = 0;
        }
    }
    else
    {
        if (rot_val > (rot_range - 1)) {
            rot_val = rot_range - 1;
        }
    }
}

/**
 * @brief 
 * 
 * @return none
 */
void rot_ccw(void)
{
    rot_val--;
    if (rot_cyc)
    {
        if (rot_val == 0xFF) {
            rot_val = rot_range - 1;
        }
    }
    else
    {
        if (rot_val == 0xFF) {
            rot_val = 0;
        }
    }
}

void __attribute__((interrupt(PORT3_VECTOR))) isr_port3(void)
{
    switch(P3IV)
    {
        case SWITCH0_IV_VAL: switch_0_pressed(); break;
        case SWITCH1_IV_VAL: switch_1_pressed(); break;
        case ROTA_IV_VAL:
            if ((ROTB_IN & ROTB_PIN) != 0) {
                // clockwise rotation
                rot_cw();
            } else {
                // counterclockwise rotation
                rot_ccw();
            }
            break;
        case ROTSW_IV_VAL: rot_pressed(); break;
        default: break;
    }
}
//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
