#include "Utlis.h"

void setColor(int color)
{
    /*
    -------------------------------------------------------
    Objective:
        Change the text color of the console output.

    Input:
        - int color:
            The desired color code supported by the Windows console
            (e.g., 0 = Black, 7 = White, 12 = Light Red, etc.)

    Output:
        - None (void function)
            The console text color is changed for subsequent printed text.
    -------------------------------------------------------
    */
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
