/*
 * Program: UI(286) Text Editor
 * Author: Edward Bierens
 * Date Created: Wednesday November 26th, 2025
 * 
 * Description: This is a basic text editor that allows you to display and type text 
 * onto the screen. To create a new line, use the Enter key, and to exit the program, use
 * the key combination Control + X. This software is still in progress; saving and scrolling 
 * are not implemented yet.
 * 
 */

#include <string.h>
#include <textmode.h>
#include <speaker.h>
#include <time.h>
#include <disk.h>
#include <file.h>

#undef DATA_SEGMENT
#define DATA_SEGMENT 0x0480 // Data segment value 

// Entry point (do not modify, copy and paste this to the beginning of your program after your includes)
void main();
void __far entrypoint() {

    // Set the data segment
    __asm {
        mov ax, DATA_SEGMENT
        mov ds, ax
    }

    // Call the program's main function
    main();

    // Exit back into the kernel
    return;
}

// Forward declare the file name
extern char filename[13];

// Helper function to clear the screen
void ClearWorkspace() {
	int x, y;
    	for (x = 1; x < TM_WIDTH-2; x++) 
		for (y = 2; y < TM_HEIGHT-2; y++)
            		TM_ClearChar(x, y, BG_TEAL);
}

// Main program code
void main() {

    // Initialize temporary variables (place text buffer at address 0x10000)
    unsigned short x,y,i;
    char c = 0;
    char __far * document = (char __far *) 0x10000000L;
    unsigned short p = 0;
    unsigned short tmp;
    short res;

    // Initialize window
    TM_BlankScreen(BG_TEAL);
    TM_TUIInit("\xDB UI(286) TEXT \xDB", BG_TEAL | FG_CYAN);

    // Place corner window characters
    TM_PutChar(0xD5, 0, 1, BG_TEAL | FG_YELLOW);
    TM_PutChar(0xD4, 0, TM_HEIGHT-2, BG_TEAL | FG_YELLOW);
    TM_PutChar(0xB8, TM_WIDTH-1, 1, BG_TEAL | FG_YELLOW);
    TM_PutChar(0xBE, TM_WIDTH-1, TM_HEIGHT-2, BG_TEAL | FG_YELLOW);

    // Draw horizontal window lines
    for (x = 1; x < TM_WIDTH-1; x++) {
        TM_PutChar(0xCD, x, 1, BG_TEAL | FG_YELLOW);
        TM_PutChar(0xCD, x, TM_HEIGHT-2, BG_TEAL | FG_YELLOW);
    }

    // Draw vertical window lines
    for (y = 2; y < TM_HEIGHT-2; y++) {
        TM_PutChar(0xB3, 0, y, BG_TEAL | FG_YELLOW);
        TM_PutChar(0xB3, TM_WIDTH-1, y, BG_TEAL | FG_YELLOW);
    }

    // Prompt for either a new document or to open a file
    TM_PutStr("Welcome to the UI(286) Text Editor!", 1, 2, BG_TEAL | FG_WHITE);
    TM_PutStr("What would you like to do?", 1, 3, BG_TEAL | FG_WHITE);
    TM_PutStr("N = New Document", 1, 5, BG_TEAL | FG_YELLOW);
    TM_PutStr("O = Open File", 1, 6, BG_TEAL | FG_MAGENTA);
    TM_PutStr("Q = Quit Program", 1, 7, BG_TEAL | FG_RED);
    TM_SetCursor(1, 8);

    // Hang until a character is selected
    while (1) {
      
        // Get character
        c = GetChar_H();

        // Get a file's name with O
        if (c == 'o' || c == 'O') {
    	    TM_PutStr("What file would you like to open? ", 1, TM_HEIGHT-3, BG_TEAL | FG_RED);
	    i = 0;
	    x = 35;

	    // Get the name of the file
	    do {

		// Get character and determine what it is
		c = GetChar_H();
		switch (c) {
			case 0x8: // Backspace

				// If not at beginning, step back one character
				if (i > 0) { 
					i--;
					filename[i] = 0;
					x--;
					TM_PutChar(0, x, TM_HEIGHT-3, BG_TEAL | FG_WHITE); // Foreground isn't necessary, but added it for consistency
				} else Beep(2300, 500000);
				break;

			case 0xD: // Enter 

				// If at beginning, ignore, otherwise finish the file name with a null character
				if (i == 0) {
					Beep(2300, 500000);
					c = 0;
				} else filename[i] = 0;
				break;

			case 0x18: // Exit
				return;

			default: // Actual valid character
				
				// If not at end, add a new character
				if (i < 13) {
					filename[i] = c;
					i++;
					TM_PutChar(c, x, TM_HEIGHT-3, BG_TEAL | FG_WHITE);
					x++;
				}

		}
	    } while (c != 0xD);
	  
	    // Check where the file exists in the file system. If so, open it, if not just create a new file
	    res = OpenFile(filename, document);
	    if (res < 0) {
		    TM_PutStr("File could not be found!", 1, TM_HEIGHT-4, BG_TEAL | FG_RED);
		    Delay(3000000);
		    ClearWorkspace();
		    break;
	    }
	    Delay(3000000);

	    // Prepare to print out file contents
	    ClearWorkspace();
	    p = 0;
	    x = 1;
	    y = 2;
	    res = 0;

	    // Print out file contents in the text editor
	    while (!res) {

		// Check what kind of character is present
		switch (document[p]) {
			case 0xD: // Carriage Return (part of new line on Windows-formatted files)
				continue;
			case 0x0: // End of file (break out of loop)
				res = 1;
				continue;
			case 0xA: // New Line (entire new line indicator on Unix-formatted files)
				x = 1;
				y++;
				if (y == TM_HEIGHT-2) res = 1;
				break;
			default: // Valid character
				if (x > 0 && x < TM_WIDTH-1 && y > 1 && y < TM_HEIGHT-2) TM_PutChar(document[p], x, y, BG_TEAL | FG_WHITE);
				x++;
		}
		p++;
	    }
            break;

        // Create a new buffer with N
        } else if (c == 'n' || c == 'N') {
            ClearWorkspace();
	    break;

        // Exit the program with Q
        } else if (c == 'q' || c == 'Q') return;


    }

    // Go to the beginning line of the text editor
    TM_SetCursor(1, 2);
    x = 1;
    y = 2;
    p = 0;

    // Get characters and determine
    do {

        // Get character
        c = GetChar_H();

        // Enable backspace functionality
        if (c == 0x8) {

            // Beep and do nothing else if at the very beginning
            if (p == 0) {
                Beep(1046, 25000);
                Beep(1196, 25000);
                Beep(1046, 25000);
                continue;
            }

            // "Delete" last character
            p--;

            // Determine if at beginning of new row
            if (x == 1) {

                // Determine if on first row 
                if (y == 2) {

                    // Temporary code (will beep)
                    Beep(1046, 25000);
                    Beep(1196, 25000);
                    Beep(1046, 25000);
                    continue;

                } else { // Not on first row (go back to previous line)

                    // Otherwise go back one row and go to end of line
                    y--;
                    x = TM_WIDTH-2;

                    // Decrease current X coordinate until it reaches beginning or finds end of the line on display
                    TM_ClearChar(x, y, BG_TEAL);
                    while (TM_PeekChar(x-1,y) == 0 && x > 1) {
                        x--;
                    }

                }

            // If not at beginning of line, just clear the current character and go back
            } else {
                x--;
                TM_ClearChar(x, y, BG_TEAL);
            }

            // Reset Cursor and continue
            TM_SetCursor(x, y);
            continue;

        }

        // Determine whether new line is needed
        if (c == 0xD || x == TM_WIDTH-1) {
            if (c == 0xD) document[p] = 0xA;
            x = 1;
            y++;
        }

        // Print out character 
        if (c != 0xD) {
            document[p] = c;
            TM_PutChar(c, x, y, BG_TEAL | FG_WHITE);
            x++;
        }

        // Reset Cursor and increase index
        TM_SetCursor(x, y);
        p++;

    } while (c != 0x18); // Reserve the character generated by Control + S for exiting the software

}

// File name declaration goes here
char filename[13];
