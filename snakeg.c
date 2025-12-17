#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

int rgen(int no);
void intro();
void gplay();
void hideCursor();
void resetCursorPosition();
void input();
void rules();
void gao();
void board();
void hscore(int sc);

int i,j,bx=30,by=100,frx=0,fry=0,len=0,hx,hy,tail[100][2],lent=-1,prex,prey,grun=1,highScore=0,cscore=0;
char head='O',body='o',bdy[30][100],move='p',dir='d';//dir d is default firection to start moving

int main()
{
    int choice;
    FILE *fp;
    fp = fopen("highscore.txt", "r");
    if (fp == NULL) {
        // File doesn't exist yet — create it with score 0
        fp = fopen("highscore.txt", "w");
        if (fp != NULL) {
            fprintf(fp, "0");
            fclose(fp);
        }
        return 0;
    }

    fscanf(fp, "%d", &highScore);
    fclose(fp);
    while(choice-1)
    {
        intro();
        printf("Enter your choice : ");
        scanf("%d",&choice);

        switch (choice)
        {
        case 1:gplay();
            break;
        case 2:rules();
            break;
        case 3:choice=1;
            break;
        default:printf("Invalid Input\n");
            break;
        }
    }
    
}

void intro()
{
    printf("+--------------------------------------------------------------------------------------------------+\n");
    printf("|                                                                                                  |\n");
    printf("|                     _________    _   __    ________  ___   ___      ________                     |\n");
    printf("|                    / _______/   / | / /   / ____  /  |  | /  /     / ______/                     |\n");
    printf("|                   \\\\______     /  |/ /   / /___/ /   |  |/  /     / /____                        |\n");
    printf("|                    \\____  \\   / /|  /   / ____  /    |     /     / ______/                       |\n");
    printf("|                   ______/ /  / / | /   / /   / /     |  |\\ \\    / /____                          |\n");
    printf("|                  /_______/  /_/  |/   /_/   /_/      |__| \\__\\ /______/                          |\n");
    printf("|                                                                                                  |\n");
    printf("|                    ( Please use full screen mode for the best experience)                        |\n");
    printf("|                          _     _     __    _                                                     |\n");
    printf("|                         / \\   / \\   / \\   / \\                                                    |\n");
    printf("|________________________/  __\\/  __\\/  __\\/ __\\___________________________________________________|\n");
    printf("|_______________________/  /__/  /__/  /__/  /_____________________________________________________|\n");
    printf("|                       | /\\   / \\   / \\   /  \\ \\____                                              |\n");
    printf("|                       |/  \\_/   \\_/   \\_/    \\    o\\                                             |\n");
    printf("|                                               \\____/--<                                          |\n");
    printf("|                                                                                                  |\n");
    printf("|                            M E N U   O P T I O N S                                               |\n");
    printf("|                          ---------------------------                                             |\n");
    printf("|                                                                                                  |\n");
    printf("|                        [ 1 ]  PLAY               (Type 1 and Enter)                              |\n");
    printf("|                                                                                                  |\n");
    printf("|                        [ 2 ]  RULES And GUIDE    (Type 2 and Enter)                              |\n");
    printf("|                                                                                                  |\n");
    printf("|                        [ 3 ]  QUIT               (Type 3 and Enter)                              |\n");
    printf("|                                                                                                  |\n");
    printf("+--------------------------------------------------------------------------------------------------+\n");
    //Initial board features appending to the array
    for(i=0;i<bx;i++)
    {
        for(j=0;j<by;j++)
        {
            if((i==0 && j==0) || ((i==0 && j==by-1) || (i==bx-1 && j==0) || (i==bx-1 && j==by-1)))
                bdy[i][j]='+';
            else if(i==0 || i==bx-1)
                bdy[i][j]='-';
            else if(j==0 || j==by-1)
                bdy[i][j]='|';
            else
                bdy[i][j]='.';
        }
        
    }
}

void rules()
{
    printf("+--------------------------------------------------------------------------------------------------+\n");
    printf("|                                               _   _  _______                                     |\n");
    printf("| _____  _    _ _      ______  _____     /\\     | \\ || |  __  \\   _____ _    _ _____ _____  ______ |\n");
    printf("||  __ \\| |  | | |    |  ____|/ ____|   /  \\    |  \\|| | |  | |  / ____| |  | |_   _|  __ \\|  ____||\n");
    printf("|| |__) | |  | | |    |  __|_  \\__     / /\\ \\   | . ` || |  | | | |  __| |  | | | | | |  | | |__   |\n");
    printf("||  _  /| |__| | |____| |____ ____) | / ____ \\  | |\\  || |__| | | | |_ | |__| |_| |_| |__| | |____ |\n");
    printf("||_| \\_\\ \\____/|______|______|_____/ /_/    \\_\\ |_| \\_||_____/   \\_____|\\____/|_____|_____/|______||\n");
    printf("|                                                                                                  |\n");
    printf("|     1. ooooO -> Is the Snake with the head -> O and body -> o                                    |\n");
    printf("|                                                                                                  |\n");
    printf("|     2. Snake can be controled by the following keys                                               |\n");
    printf("|          = 'w' -> up                                                                             |\n");
    printf("|          = 'a' -> left                                                                           |\n");
    printf("|          = 's' -> down                                                                           |\n");
    printf("|          = 'd' -> right                                                                          |\n");
    printf("|          = 'x' -> quit                                                                           |\n");
    printf("| NOTE:If you are moving in one direction,then you cannot immediately switch to opposite direction |\n");
    printf("|                                                                                                  |\n");
    printf("|     3. @ -> Food of the snake which grows the snake by 1                                         |\n");
    printf("|                                                                                                  |\n");
    printf("|     4. Each Food gives 10 points to your total score                                             |\n");
    printf("|                                                                                                  |\n");
    printf("|     5. Snake can have maximum lenght of 100 and you win                                          |\n");
    printf("|                                                                                                  |\n");
    printf("|     6. If Snake touches the boundries, it will be eliminated                                     |\n");
    printf("|                                                                                                  |\n");
    printf("|     7. Snake cannot eat its own body,otherwise it will be eliminated                             |\n");
    printf("+--------------------------------------------------------------------------------------------------+\n");
}
void gao(int wonf)
{ 
    printf("\n\n\n\n");
    for (i = 0; i < (bx/2)-4; i++) {
            for (j = 0; j < by; j++) {
                printf("%c", bdy[i][j]);
            }
            printf("\n");
        }  
    if(wonf)
    {
        printf("+--------------------------------------------------------------------------------------------------+\n");                                                                                               
        printf("|                   ___    _   __  __  ____     ___  __      __ ____  ____                         |\n");
        printf("|                  / __|  / \\ |  \\/  ||  __|   / _ \\ \\ \\    / /|  __||  _ \\                        | \n");
        printf("|                 | | _  / _ \\| |\\/| || |__   | | | | \\ \\  / / | |__ | |_| |                       |\n");
        printf("|                 | |_| | / \\ | |  | ||  __|  | |_| |  \\ \\/ /  |  __||  _  /                       |\n");
        printf("|                 \\____|/_/ \\_\\_|  |_||____|   \\___/    \\__/   |____||_| \\_\\                       |\n");
        printf("+--------------------------------------------------------------------------------------------------+\n");
        printf("|                  CURRENT SCORE : %d                       HIGH SCORE : %d                  |\n",cscore,highScore);
        printf("+--------------------------------------------------------------------------------------------------+\n");
    }
    else

    {
        printf("+--------------------------------------------------------------------------------------------------+\n");
        printf("|                    __   __   ____   _    _     _      _    ____    _   _                         |\n");
        printf("|                    \\ \\ / /  /    \\ | |  | |   | |    | |  /    \\  | \\ | |                        |\n");
        printf("|                     \\   /  |      || |  | |   | | /\\ | | |      | |  \\| |                        |\n");
        printf("|                      | |   |      || |__| |   | |/  \\| | |      | | |\\  |                        |\n");
        printf("|                      |_|    \\____/  \\____/     \\_/\\__/    \\____/  |_| \\_|                        |\n");
        printf("+--------------------------------------------------------------------------------------------------+\n");
        printf("+--------------------------------------------------------------------------------------------------+\n");
        printf("|                    CURRENT SCORE : 1000                     HIGH SCORE : 1000                    |\n");
        printf("+--------------------------------------------------------------------------------------------------+\n");
    }
    for (i = (bx/2)+5; i < bx; i++) {
            for (j = 0; j < by; j++) {
                printf("%c", bdy[i][j]);
            }
            printf("\n");
        } 
}

void hscore(int sc) {
    FILE *fp = fopen("highscore.txt", "w");
    if (fp == NULL) {
        printf("Error updating high score!\n");
        return;
    }
    fprintf(fp, "%d", sc);
    fclose(fp);
    
}

int rgen(int no)
{
    srand(time(NULL));
    return ((rand() % no)+1);
}

// Function to hide the cursor (prevents flickering)
void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

// Function to reset the cursor position (smoother than clearing screen)
void resetCursorPosition() {
    HANDLE hOut;
    COORD Position;
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    Position.X = 0;
    Position.Y = 0;
    SetConsoleCursorPosition(hOut, Position);
}



void board()
{
    do      // making the berry at start and every time head eats it
    {
        frx=rgen(bx-1);
        fry=rgen(by-1);
       
    }while((frx == hx && fry == hy) || bdy[frx][fry]==body || frx==0 || frx==bx-1 || fry==0 || fry==by-1);// here bdy[ranx][rany]==head cannot be used since @ will replace head
    bdy[frx][fry]='@';
}

void input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            if (dir != 'd') dir = 'a'; // prevent reversing into itself
            break;
        case 'd':
            if (dir != 'a') dir = 'd';
            break;
        case 'w':
            if (dir != 's') dir = 'w';
            break;
        case 's':
            if (dir != 'w') dir = 's';
            break;
        case 'x':
            gao(1);
            exit(0);
        }
    }
}

void gplay()
{
    hx = rgen(bx - 1);
    hy = rgen(by - 1);
    board();  // place first fruit

    while (lent<100)
    {
        // Move head in direction
        prex = hx;
        prey = hy;
        switch (dir)
        {
            case 'a': hy--; break;
            case 'd': hy++; break;
            case 'w': hx--; break;
            case 's': hx++; break;
            
        }

        // Check for collisions
        if (hx == 0 || hx == bx - 1 || hy == 0 || hy == by - 1 || bdy[hx][hy] == body)
        {
            gao(1);
            break;
        }

        // Shift tail positions
        if (lent >= 0)
        {
            for (i = lent; i > 0; i--) {
                tail[i][0] = tail[i - 1][0];
                tail[i][1] = tail[i - 1][1];
            }
            tail[0][0] = prex;
            tail[0][1] = prey;
        }

        // Check if fruit eaten
        if (hx == frx && hy == fry)
        {
            lent++;
            tail[lent][0] = prex;
            tail[lent][1] = prey;
            cscore=(lent+1)*10;
            if(highScore<cscore)
            {
                highScore=cscore;
            }
            board(); // create new fruit
        }

        // Reset screen and hide cursor
        hideCursor();
        resetCursorPosition();

        // Rebuild board each frame
        for (i = 1; i < bx - 1; i++) {
            for (j = 1; j < by - 1; j++) {
                if (bdy[i][j] != '@') bdy[i][j] = '.'; // clear except fruit
            }
        }

        // Draw head and tail
        for (i = 0; i <= lent; i++) {
            bdy[tail[i][0]][tail[i][1]] = body;
        }
        bdy[hx][hy] = head;

        // Print board
        printf("Score = %d                                                                  High Score=%d                 \n",cscore,highScore);
        for (i = 0; i < bx; i++) {
            for (j = 0; j < by; j++) {
                printf("%c", bdy[i][j]);
            }
            printf("\n");
        }

        // Handle input and delay
        input();
        Sleep(10);
    }
    hscore(highScore);
    if(len==100)
    {
        gao(0);
    }
}


