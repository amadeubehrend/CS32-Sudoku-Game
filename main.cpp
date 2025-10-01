//
//  main.cpp
//  SudokuGame
//
//
#include <iostream>
#include <string>
#include <cassert>
#include "Cell.h"
#include "Board.h"
#include "NumberSet.h"
#include "Game.h"

using namespace cs32;
using namespace std;

void clearScreen( );
void beep();

int main()
{
    using namespace cs32;
    using namespace std;
    
    // test code for NumberSet
     NumberSet set1;
     assert( set1.notFound( 12 ) );
     NumberSet set2( 1, 2, 3, 4, 5, 6, 7, 8 );
     assert( set2.notFound( 12 ) );
     assert( !set2.notFound( 3 ) );

    
     // test code for Cell
     Cell c;
     assert( c.getValue() == 0 );
     assert( !c.isImmutable( ) );
     c.setValue( 5 );
     c.setImmutable( true );
     assert( c.getValue( ) == 5 );
     assert( c.isImmutable( ) );
    
    

     // test code for Board
     Board b;
     b.cheat( "53..7....|6..195...|.98....6.|8...6...3|4..8.3..1|7...2...6|.6....28.|...419..5|....8..79" );
     assert( b.completed() == false );
     assert( b.evaluate() == 30 );
     c = b.getValue( 1, 1 );
     assert( c.getValue() == 5 );
     assert( c.isImmutable() );
     c = b.getValue( 1, 3 );
     assert( c.getValue() == 0 );
     assert( !c.isImmutable() );    
    
    //My tests
    Board b1;
    b1.cheat("534678912|672195348|198342567|859761423|426853791|713924856|961537284|287419635|345286179");
    assert(b1.evaluate() == 100);
    assert(b1.completed());
    //One mistake causes four to now be incorrect
    Board b2;
    b1.cheat("534678912|672195348|198342567|859761423|426853791|713924856|961537284|287419635|345286178");
    assert(b1.evaluate() == 77);
    assert(!b1.completed());
    
    NumberSet s1;
    assert(s1.notFound(5));
    
    NumberSet s2(1, 2, 3, 4, 5, 6, 7, 7);
    assert(!s2.notFound(3));
    assert(s2.notFound(8));
    
    NumberSet s3(3, 4, 5, 5, 1, 6, 7, 8);

    Cell c1;
    assert(c1.getValue() == 0);
    assert(c1.isImmutable() == false);
    c1.setValue(8);
    assert(c1.getValue() == 8);
    c1.setImmutable(true);
    assert(c1.isImmutable() == true);
    assert(!c1.isValueOK(c1.getValue(), s1, s2, s3));
    c1.setValue(9);
    assert(c1.isValueOK(c1.getValue(), s1, s2, s3));
    
    //cerr << "Run Successful" << endl;
    
    
    clearScreen();
    
    Game game;
    game.buildRandomBoard();

    int row, column, value;
    bool result = true;
    std::string action, message = "(s)et (e)valuate (q)uit: ";
    cout << game.display( message ) << endl;
    
    do
    {
        getline( cin, action );
        while (action.size() == 0)
        {
            getline( cin, action );  // no blank entries allowed....
        }
        switch (action[0])
        {
            default:   // if bad move, nobody moves
                beep( );  // beep
                continue;
            case 'Q':
            case 'q':
                return 0;
            case 'S':
            case 's':
                cout << "row:";
                cin >> row;
                cout << "column:";
                cin >> column;
                cout << "value:";
                cin >> value;
                cout << endl;
                
                result = game.acceptValue( value, row, column );
                if (!result)
                    beep();  // beep
                cout << game.display( message ) << endl;
                break;
            case 'E':
            case 'e':
                cout << "evaluate:" << game.evaluate() << endl;
                cout << game.display( message ) << endl;
                break;
        }
        
    } while( !game.completed()  );
    
    return( 0 );
}



///////////////////////////////////////////////////////////////////////////
//  clearScreen and beep implementations
///////////////////////////////////////////////////////////////////////////

// DO NOT MODIFY OR REMOVE ANY CODE BETWEEN HERE AND THE END OF THE FILE!!!
// THE CODE IS SUITABLE FOR VISUAL C++, XCODE, AND g++ UNDER LINUX.

// Note to Xcode users:  clearScreen() will just write a newline instead
// of clearing the window if you launch your program from within Xcode.
// That's acceptable.

#ifdef _MSC_VER  //  Microsoft Visual C++

#include <windows.h>

void clearScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    DWORD dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    COORD upperLeft = { 0, 0 };
    DWORD dwCharsWritten;
    FillConsoleOutputCharacter(hConsole, TCHAR(' '), dwConSize, upperLeft,
                               &dwCharsWritten);
    SetConsoleCursorPosition(hConsole, upperLeft);
}

void beep()
{
    cout << '\a' << endl;
}

#endif

#ifdef __APPLE__

#include <cstring>

void clearScreen()  // will just write a newline in an Xcode output window
{
    using namespace std;
    static const char* term = getenv("TERM");
    if (term == nullptr  ||  strcmp(term, "dumb") == 0)
    {
        cout << endl << endl << endl << endl << endl << endl << endl << endl;;
    }
    else
    {
        static const char* ESC_SEQ = "\x1B[";  // ANSI Terminal esc seq:  ESC [
        cout << ESC_SEQ << "2J" << ESC_SEQ << "H" << flush;
    }
}

void beep()
{
    // system( "/usr/bin/osascript -e  \"beep 1\"" );
    printf("%c", 7);
    system( "echo $'\\a'" );
    //NSBeep();
}

#endif

#if __unix__ // not Microsoft Visual C++, not Mac, so assume UNIX interface

#include <cstring>

void clearScreen()  // will just write a newline in an Xcode output window
{
    using namespace std;
    static const char* term = getenv("TERM");
    if (term == nullptr  ||  strcmp(term, "dumb") == 0)
    {
        cout << endl << endl << endl << endl << endl << endl << endl << endl;;
    }
    else
    {
        static const char* ESC_SEQ = "\x1B[";  // ANSI Terminal esc seq:  ESC [
        cout << ESC_SEQ << "2J" << ESC_SEQ << "H" << flush;
    }
}

void beep()
{
    cout << '\a' << endl;
}

#endif

