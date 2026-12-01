#include "assignment2.h"

// LCD Configuration
LCD_st myLCD = {
    {EN_PORTB, 12},  // D7
    {EN_PORTB, 13},  // D6
    {EN_PORTB, 14},  // D5
    {EN_PORTB, 15},  // D4
    {EN_PORTA, 8},   // EN
    {EN_PORTA, 11}   // RS
};

// Keypad Configuration (4x4 matrix)
KEYPAD_st myKeypad = {
    // Row pins (outputs)
    {
        {EN_PORTA, 4},  
        {EN_PORTA, 5},  
        {EN_PORTA, 6},  
        {EN_PORTA, 7}   
    },
    // Column pins (inputs with pull-up)
    {
        {EN_PORTB, 11},  
        {EN_PORTB, 10},  
        {EN_PORTB, 1},  
        {EN_PORTB, 0}  
    }
};

// Buffer to store typed characters
#define MAX_CHARS 32
static char textBuffer[MAX_CHARS + 1];  // +1 for null terminator
static uint8_t cursorPos = 0;
static uint8_t currentRow = 0;
static uint8_t currentCol = 0;
static uint8_t keypadMode = 0;  

/*
 * Mode 0 Mapping:
 * A  B  C  D
 * E  F  G  H
 * I  J  K  L
 * M  N  del  Mode
 * 
 * Mode 1 Mapping:
 * O  P  Q  R
 * S  T  U  V
 * W  X  Y  Z
 * *  #  clr Mode
 */
static char mapKeyToLetter(char key)
{
    if (keypadMode == 0)
    {
        // First letter set: A-O
        switch(key)
        {
            case '0': return 'A';
            case '1': return 'B';
            case '2': return 'C';
            case '3': return 'D';
            case '4': return 'E';
            case '5': return 'F';
            case '6': return 'G';
            case '7': return 'H';
            case '8': return 'I';
            case '9': return 'J';
            case 'A': return 'K';
            case 'B': return 'L';
            case 'C': return 'M';
            case 'D': return 'N';
            case 'E': return '\b'; // Backspace/delete
            case 'F': return '\t';  // Tab character signals mode switch
            default:  return '\0';
        }
    }
    else
    {
        // Second letter set: O-Z, *, #
        switch(key)
        {
            case '0': return 'O';
            case '1': return 'P';
            case '2': return 'Q';
            case '3': return 'R';
            case '4': return 'S';
            case '5': return 'T';
            case '6': return 'U';
            case '7': return 'V';
            case '8': return 'W';
            case '9': return 'X';
            case 'A': return 'Y';
            case 'B': return 'Z';
            case 'C': return '*';
            case 'D': return '#';
            case 'E': return '\r';  // Clear all 
            case 'F': return '\t';  // Tab character signals mode switch
            default:  return '\0';
        }
    }
}



static void addCharacter(char ch)
{
    if (cursorPos < MAX_CHARS)
    {
        // Add character to buffer
        textBuffer[cursorPos] = ch;
        cursorPos++;
        textBuffer[cursorPos] = '\0';  // Null terminate
        
        // Display character on LCD
        LCD_sendChar(myLCD, ch);
        
        // Update cursor position
        currentCol++;
        if (currentCol >= 16)  // LCD is 16 characters wide
        {
            currentCol = 0;
            currentRow = (currentRow + 1) % 2;  // Toggle between row 0 and 1
            LCD_setCursor(myLCD, currentRow, currentCol);
        }
    }
}


static void deleteCharacter(void)
{
    if (cursorPos > 0)
    {
        // Remove character from buffer
        cursorPos--;
        textBuffer[cursorPos] = '\0';
        
        // Move cursor back
        if (currentCol > 0)
        {
            currentCol--;
        }
        else
        {
            // Wrap to previous line
            currentRow = (currentRow == 0) ? 1 : 0;
            currentCol = 15;
        }
        
        // Set cursor position and write space to clear character
        LCD_setCursor(myLCD, currentRow, currentCol);
        LCD_sendChar(myLCD, ' ');
        LCD_setCursor(myLCD, currentRow, currentCol);
    }
}

static void clearAll(void)
{
    // Clear the LCD
    LCD_clear(myLCD);
    
    // Reset buffer and cursor positions
    textBuffer[0] = '\0';
    cursorPos = 0;
    currentRow = 0;
    currentCol = 0;
    
    // Set cursor to home position
    LCD_setCursor(myLCD, 0, 0);
}


void APP_Init(void)
{
    // Enable AFIO clock and disable JTAG to free up pins
    SET_BIT(RCC->RCC_APB2ENR, 0);  // AFIO clock enable (bit 0)
    RCC->RCC_APB2ENR |= (1 << 0);  // Enable AFIO clock
    AFIO->MAPR &= ~(0x7 << 24);    // Clear SWJ_CFG bits
    AFIO->MAPR |= (0x2 << 24);     // Set to 010 (JTAG-DP Disabled, SW-DP Enabled)
    
    LCD_init(myLCD);
    LCD_clear(myLCD);
    KEYPAD_init(myKeypad);
    
    // Initialize buffer
    textBuffer[0] = '\0';
    cursorPos = 0;
    currentRow = 0;
    currentCol = 0;
    
    // Set initial cursor position
    LCD_setCursor(myLCD, 0, 0);
}


void APP_Loop(void)
{
    char key;
    char letter;
    
    // Wait for key press
    key = KEYPAD_getKeyPressed(myKeypad);
    
    // Map key to letter
    letter = mapKeyToLetter(key);
    
    if (letter == '\t')
    {
        // Mode switch key
        keypadMode = (keypadMode == 0) ? 1 : 0;
    }
    else if (letter == '\r')
    {
        // Clear all
        clearAll();
    }
    else if (letter == '\b')
    {
        // Backspace key
        deleteCharacter();
    }
    else if (letter != '\0')
    {
        // Valid letter - add to display
        addCharacter(letter);
    }
}


void APP_Start(void)
{
    // Initialize once
    APP_Init();
    
    // Run forever
    while (1)
    {
        APP_Loop();
    }
}