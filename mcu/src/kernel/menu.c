/** ---------------------------------------------------------------------------
 * 
 * GORTOS
 * gort menu system
 * 
 * created by rdupu13
 * 
 * @file menu.c
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------

#include "kernel/menu.h"

// devices
#include "devices/dial.h"
#include "devices/lcd.h"
#include "devices/rot.h"
#include "devices/temp.h"

// drivers
#include "drivers/patterns.h"

// kernel
#include "kernel/gio.h"
#include "kernel/gstr.h"
#include "kernel/gsys.h"


//-----------------------------------------------------------------------------
//  GLOBAL VARIABLES
//-----------------------------------------------------------------------------

unsigned char cur_menu;
unsigned char cur_opt;

char menu_txt[] = 
"\
Previous screen    \0\
Submenu            \0\
Entry           XXX\0\
Toggle    [on] off \
";

char period_str[] = "0.0 s";
char temp_str[] = "00.0\xDF";


//-----------------------------------------------------------------------------
//  FUNCTIONS
//-----------------------------------------------------------------------------

void menu_print_row(unsigned char row);


/**
 * @brief 
 * 
 * @return 
 */
void menu_init(void)
{
    menu_sel(0);
}

/**
 * @brief
 * 
 * @return 
 */
void menu_update(void)
{
    lcd_contrast_set(lcd_contrast);

    if (cur_opt != rot_val) {
        cur_opt = rot_val;
    }

    gout = 1;
    ghome();
    
    unsigned char r;
    for (r = 0; r < NUM_LINES; r++) {
        menu_print_row(r);
    }

    gout = 0;
}

void menu_print_row(unsigned char row)
{
    char *raw_menu_row;

    char *raw_temp_str;
    char *dec_window_size;

    switch (cur_menu)
    {
        case 1:
        if (cur_opt == row) {
            helloworld("\x03");
        } else {
            helloworld(" ");
        }
        raw_menu_row = (char *) (menu_txt + ((row << 4) + (row << 2)));
        helloworld(raw_menu_row);
        break;

        case 0:
        switch (row)
        {    
            // row 0: current pattern name ------------------------
            case 0:
            helloworld("\x01\x02\x03 ");
            helloworld(cur_pattern_name); // TODO: fix how this renders
            helloworld("\n");
            break;
            // ----------------------------------------------------

            // row 1: led patterns + heartbeat period -------------
            case 1:
            helloworld("Period = ");
            char *raw_period_str = uint_to_dec(pot_get(1));
            if (gstr_len(raw_period_str) < 3) {
                period_str[0] = '0';
                period_str[2] = raw_period_str[0];
            } else {
                period_str[0] = raw_period_str[0];
                period_str[2] = raw_period_str[1];
            }
            helloworld(period_str);
            helloworld("\n");
            break;
            // ----------------------------------------------------

            // row 2: temperature reading in celsius --------------
            //      + averaging window size
            case 2:
            raw_temp_str = uint_to_dec(cur_temp);
            if (gstr_len(raw_temp_str) < 3) {
                temp_str[0] = '0';
                temp_str[1] = raw_temp_str[0];
                temp_str[3] = raw_temp_str[1];
            } else {
                temp_str[0] = raw_temp_str[0];
                temp_str[1] = raw_temp_str[1];
                temp_str[3] = raw_temp_str[2];
            }
            helloworld(temp_str);
            helloworld("C       ");
            helloworld("N = ");
            dec_window_size = uint_to_dec(window_size);
            if (gstr_len(dec_window_size) < 2) {
                helloworld("0"); // stupid required leading zero
            }
            helloworld(dec_window_size);
            helloworld("\n");
            break;
            // ----------------------------------------------------

            // row 3: print system time ---------------------------
            case 3:
            print_systime();
            break;
            // ----------------------------------------------------

            default: break;
        }
        break;
        default: break;
    }
}

/**
 * @brief 
 * 
 * @return 
 */
void menu_sel(unsigned char sel)
{
    cur_opt = 0;;
    rot_set(0, 4);

    if (sel > NUM_MENUS) {
        sel = NUM_MENUS;
    }

    cur_menu = sel;
    menu_update();
    //switch (sel){
    //    case 0: break;
    //    case 1: break;
    //    default: break;
    //}
}

/**
 * @brief 
 * 
 * @return 
 */
void menu_pressed(void)
{
    cur_menu ^= 1;
}

/**
 * @brief 
 * 
 * @return 
 */
void menu_cw(void)
{

}

/**
 * @brief 
 * 
 * @return 
 */
void menu_ccw(void)
{

}
//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
