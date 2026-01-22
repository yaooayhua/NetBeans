/*****************************************************************
* FILE NAME: LCD Display
* MODULE NAME: LCD Display
* PROGRAMMER: 
* DESCRIPTION: Display specific string or logo on LCD screen.
*              Demonstrates both graphic and text mode operations.
* REVISION: 01.00
*****************************************************************/

/*========================================*
* I N C L U D E S                        *
*========================================*/
#include <string.h>
#include <stdio.h>
#include <ctosapi.h>
#include <stdlib.h>
#include <stdarg.h>

/*==========================================*
* D E F I N E S                            *
*==========================================*/
#define d_BUFF_SIZE 32
#define d_DISPLAY_DELAY_SHORT 300
#define d_DISPLAY_DELAY_LONG 3000
#define d_ANIMATION_STEPS 20
#define d_ANIMATION_DELAY 50

// LCD Graphic Logo "CASTLES" - Width=46, Height=5 [1,4](@ref)
const BYTE baLCDLogo[] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0xC0,0x40,0x40,0x60,0x20,0x20,0x20,0x20,
    // ... (remaining logo data)
};

// LCD Chinese Logo "CASTLES" - Width=128, Height=5 [4](@ref)
const BYTE baLCDLogo_1[] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xC0,0xC0,0x80,0x00,0x00,0x00,0x00,0x00,
    // ... (remaining logo data)
};

/*==============================================================*
* F U N C T I O N   D E C L A R A T I O N S                    *
*==============================================================*/
void InitializeDisplay(void);
void GraphicModeDemo(void);
void TextModeDemo(void);
void AnimateWindowMovement(USHORT start, USHORT end);
void DrawBasicShapes(void);

/*==============================================================*
* FUNCTION NAME: main
* DESCRIPTION: Main demonstration function for LCD display capabilities
* RETURN: int - Program exit status
* NOTES: Demonstrates both graphic and text mode operations [1,2](@ref)
*==============================================================*/
int main(int argc, char *argv[])
{
    BYTE key;
    
    // Initialize display components [2](@ref)
    InitializeDisplay();
    
    // Demonstrate graphic mode capabilities
    GraphicModeDemo();
    
    // Demonstrate text mode capabilities
    TextModeDemo();
    
    // Cleanup and exit
    CTOS_LCDTClearDisplay();
    CTOS_LCDTSelectFontSize(d_LCD_FONT_8x8);
    CTOS_BackLightSet(d_BKLIT_LCD, d_OFF);
    CTOS_KBDGet(&key);
    
    return 0;
}

/*==============================================================*
* FUNCTION NAME: InitializeDisplay
* DESCRIPTION: Initialize LCD display settings and backlight
* RETURN: void
* NOTES: Sets up display mode and basic parameters [2](@ref)
*==============================================================*/
void InitializeDisplay(void)
{
    CTOS_BackLightSet(d_BKLIT_LCD, d_ON);
    CTOS_LCDGClearCanvas();
}

/*==============================================================*
* FUNCTION NAME: GraphicModeDemo
* DESCRIPTION: Demonstrate graphic mode capabilities
* RETURN: void
* NOTES: Shows shapes, images, and animation effects [1,3](@ref)
*==============================================================*/
void GraphicModeDemo(void)
{
    USHORT ret;
    
    // Set graphic mode
    CTOS_LCDSelectMode(d_LCD_GRAPHIC_MODE);
    
    // Draw basic shapes and lines
    DrawBasicShapes();
    
    // Display graphic logo
    CTOS_LCDGShowPic(80, 0, (BYTE *)baLCDLogo, sizeof(baLCDLogo), 46);
    
    // Display text in graphic mode
    CTOS_LCDGTextOut(0, 20, "CASTLES", d_LCD_FONT_8x16, FALSE);
    CTOS_LCDGTextOut(50, 40, "Technology", d_LCD_FONT_8x8, FALSE);
    
    CTOS_Delay(d_DISPLAY_DELAY_LONG);
    
    // Window animation demonstration
    AnimateWindowMovement(0, d_ANIMATION_STEPS);
    
    // Display Chinese logo
    CTOS_LCDGShowPic(0, 30, (BYTE *)baLCDLogo_1, sizeof(baLCDLogo_1), 128);
    
    // Get current window position and return
    ret = CTOS_LCDGGetWindowOffset();
    AnimateWindowMovement(ret, 0);
}

/*==============================================================*
* FUNCTION NAME: TextModeDemo
* DESCRIPTION: Demonstrate text mode capabilities
* RETURN: void
* NOTES: Shows character and string display with formatting [2,5](@ref)
*==============================================================*/
void TextModeDemo(void)
{
    USHORT ret;
    BYTE babuff[d_BUFF_SIZE];
    int i;
    
    // Set text mode
    CTOS_LCDSelectMode(d_LCD_TEXT_MODE);
    CTOS_LCDTClearDisplay();
    
    // Display characters sequentially
    CTOS_LCDTPutch('C');
    CTOS_Delay(d_DISPLAY_DELAY_SHORT);
    
    // Display characters at specific positions
    char castles[] = "CASTLES";
    for (i = 0; i < strlen(castles); i++) {
        CTOS_LCDTPutchXY(3 + i * 2, 1, castles[i]);
        CTOS_Delay(d_DISPLAY_DELAY_SHORT);
    }
    
    // Display "Technology" string
    CTOS_LCDTGotoXY(1, 2);
    char tech[] = "Technology";
    for (i = 0; i < strlen(tech); i++) {
        CTOS_LCDTPutchXY(1 + i, 2, tech[i]);
        CTOS_Delay(d_DISPLAY_DELAY_SHORT);
    }
    
    // Demonstrate reverse display attribute
    CTOS_LCDTSetReverse(TRUE);
    CTOS_LCDTPrintXY(1, 4, "Castles");
    CTOS_LCDTPrintXY(5, 5, "Technology");
    CTOS_LCDTSetReverse(FALSE);
    
    // Display cursor position information
    memset(babuff, 0x00, sizeof(babuff));
    ret = CTOS_LCDTWhereX();
    sprintf(babuff, "X => %d", ret);
    CTOS_LCDTPrintXY(1, 7, babuff);
    
    memset(babuff, 0x00, sizeof(babuff));
    ret = CTOS_LCDTWhereY();
    sprintf(babuff, "Y => %d", ret);
    CTOS_LCDTPrintXY(10, 7, babuff);
    
    CTOS_Delay(d_DISPLAY_DELAY_LONG);
    
    // Clear display progressively
    for (i = ret; i >= 1; i--) {
        CTOS_LCDTGotoXY(1, i);
        CTOS_LCDTClear2EOL();
        CTOS_Delay(d_DISPLAY_DELAY_SHORT);
    }
    
    // Demonstrate different font sizes
    CTOS_LCDTSelectFontSize(d_LCD_FONT_8x16);
    CTOS_LCDTSetReverse(TRUE);
    CTOS_LCDTPrint("CASTLES");
    CTOS_Delay(d_DISPLAY_DELAY_SHORT);
    
    CTOS_LCDTPrintXY(1, 2, "Technology");
    CTOS_LCDTSetReverse(FALSE);
    
    CTOS_LCDTSelectFontSize(d_LCD_FONT_12x24);
    CTOS_LCDTPrintXY(1, 1, "CASTLES");
    CTOS_LCDTSetReverse(TRUE);
    CTOS_LCDTPrintXY(1, 2, "Technology");
    CTOS_LCDTSetReverse(FALSE);
}

/*==============================================================*
* FUNCTION NAME: AnimateWindowMovement
* DESCRIPTION: Smoothly animate window movement
* PARAMETERS: start - starting position, end - ending position
* RETURN: void
* NOTES: Creates smooth scrolling effect [3](@ref)
*==============================================================*/
void AnimateWindowMovement(USHORT start, USHORT end)
{
    int i;
    int step = (start < end) ? 1 : -1;
    
    for (i = start; i != end + step; i += step) {
        CTOS_LCDGMoveWindow(i);
        CTOS_Delay(d_ANIMATION_DELAY);
    }
}

/*==============================================================*
* FUNCTION NAME: DrawBasicShapes
* DESCRIPTION: Draw basic shapes and lines on canvas
* RETURN: void
* NOTES: Demonstrates basic graphic primitives [1](@ref)
*==============================================================*/
void DrawBasicShapes(void)
{
    int i;
    
    // Draw horizontal and vertical lines
    for (i = 0; i <= 127; i++) {
        CTOS_LCDGPixel(i, 10, TRUE);  // Horizontal line
        CTOS_LCDGPixel(20, i, TRUE);  // Vertical line
    }
    
    // Draw rectangles
    CTOS_LCDGSetBox(40, 17, 20, 7, 1);
    CTOS_LCDGSetBox(45, 43, 60, 7, 1);
}