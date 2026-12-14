//BSCS26106

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

void set_pixel(Picture &img, int x, int y, int r, int g, int b){
    img.pic[y][x][0]=r;
    img.pic[y][x][1]=g;
    img.pic[y][x][2]=b;
}

void draw_cell(Picture &img ,int r, int c, int id){


        if (r < 0 || r >= 20 || c < 0 || c >= 10)
        {
            return;
        }
        int y=r*30;
        int x;
        while(y < (r + 1) * 30){
            x=c*30;
            while(x < (c + 1) * 30){
                    // Grid lines
                if (x % 30 == 0 || y % 30 == 0){
                    set_pixel(img, x, y, 80, 80, 80);
                }

                // Empty cell
                else if (id == 0){
                    set_pixel(img, x, y, 0, 0, 0);
                }

                // I-piece
                else if (id == 1){
                    set_pixel(img, x, y, 0, 255, 255);
                }

                // O-piece
                else if (id == 2){
                    set_pixel(img, x, y, 255, 255, 0);
                }

                // T-piece
                else if (id == 3){
                    set_pixel(img, x, y, 128, 0, 128);
                }

                // S-piece
                else if (id == 4){
                    set_pixel(img, x, y, 0, 255, 0);
                }

                // Z-piece
                else if (id == 5){
                    set_pixel(img, x, y, 255, 0, 0);
                }
            
                // J-piece
                else if (id == 6){
                    set_pixel(img, x, y, 0, 0, 255);
                }
                // L-piece
                else if (id == 7){
                    set_pixel(img, x, y, 255, 165, 0);
                }


                x++;
            }
            y++;
    }
}

void draw_board(Picture &img, char board[][10])
{
    int r, c;
    r = 0;

    while (r < 20)
    {
        c = 0;
        while (c < 10)
        {
            draw_cell(img, r, c, board[r][c]);
            c++;
        }
        r++;
    }
}

void draw_piece(Picture &img, char piece[][4], int piece_row, int piece_col, int piece_id){

    int r,c,x,y;
    r=0;
    while(r<4){
        c=0;
        while(c<4){
            int actual_row = piece_row + r;
            int actual_col = piece_col + c;

            if(piece[r][c]==1){
                draw_cell(img, actual_row, actual_col, piece_id);
            }

            c++;
        }
        r++;
    }

}

bool check_collision(char board[][10], char piece[][4], int piece_row, int piece_col){

    int r,c,x,y;
    r=0;
    while(r<4){
        c=0;
        while(c<4){
            int actual_row = piece_row + r;
            int actual_col = piece_col + c;

            //if(piece[r][c]==1){
                
                if (piece[r][c] == 1)
                {
                    if ((actual_row < 0) || (actual_row >= 20) || (actual_col < 0) || (actual_col >= 10))
                    {
                        return true;
                    }

                    if (board[actual_row][actual_col] != 0)
                    {
                        return true;
                    }
                }

            //}

            c++;
        }
        r++;
    }
    return false;
}

void lock_piece(char board[][10], char piece[][4], int piece_row, int piece_col, int piece_id){

    if (check_collision(board, piece, piece_row, piece_col))
    {
        return;
    }
    int r,c;
    r=0;
    while(r<4){
        c=0;
        while(c<4){
            int actual_row = piece_row + r;
            int actual_col = piece_col + c;

            //if(piece[r][c]==1){
                
                if (piece[r][c] == 1)
                {
                    board[actual_row][actual_col] = piece_id;
                }

            //}

            c++;
        }
        r++;
    }

}

void copy_piece(char main_cell[][4], char piece[][4]){
    int i,j;
    i=0;
    while(i<4){
        j=0;
        while(j<4){
            main_cell[i][j]=piece[i][j];
            j++;
        }
        i++;
    }
}

void rotate_piece(char main_cell[][4], char board[][10], int main_r, int main_c){

    char temp[4][4]={0};

    int i,j;
    i=j=0;

    while(i<4){
        j=0;
        while(j<4){
            temp[j][3-i] = main_cell[i][j];
           j++; 
        }
        i++;
    }

    if (!check_collision(board, temp, main_r, main_c)){
        copy_piece(main_cell,temp);
    }
}

int clear_line(char board[][10]){
    int r=19;
    int c;  
    int i,j;
    int rows_cleared_count=0;

    while(r>=0){
        bool full=true;
        c=0;

        while(c<10){
            if(board[r][c]==0){
                full=false;
                break;
            }
            c++;
        }

        if(full==true){
            i=r;
            j=0;

            while(i>0){
                j=0;
                while(j<10){
                    board[i][j]=board[i-1][j];
                    j++;
                }
                i--;
            }
            j=0;
            while(j<10){
                board[0][j]=0;
                j++;
            }
            rows_cleared_count++;
        }

        else{
            r--;
        }
    }
    return rows_cleared_count;
}

int main() {
    img.W = 300;
    img.H = 600;

    char piece_I[4][4]={{0,0,0,0},
                        {1,1,1,1},
                        {0,0,0,0},
                        {0,0,0,0}};

    char piece_O[4][4]={{0,1,1,0},
                        {0,1,1,0},
                        {0,0,0,0},
                        {0,0,0,0}};

                        
    char piece_T[4][4]={{0,1,0,0},
                        {1,1,1,0},
                        {0,0,0,0},
                        {0,0,0,0}};

    char piece_Z[4][4]={{1,1,0,0},
                        {0,1,1,0},
                        {0,0,0,0},
                        {0,0,0,0}};

    char piece_S[4][4]={{0,1,1,0},
                        {1,1,0,0},
                        {0,0,0,0},
                        {0,0,0,0}};

    char piece_J[4][4]={{1,0,0,0},
                        {1,1,1,0},
                        {0,0,0,0},
                        {0,0,0,0}};

    char piece_L[4][4]={{0,0,1,0},
                        {1,1,1,0},
                        {0,0,0,0},
                        {0,0,0,0}};


    
    
    cout << "Q: quit\n";

    srand(time(0));

    char board[20][10]={0};
    char main_cell[4][4]={0};
    

    int i=0;
    int j=0;

    // while(i<4){
    //     j=0;
    //     while(j<4){
    //         main_cell[i][j]=piece_T[i][j];
    //         j++;
    //     }
    //     i++;
    // }

    int main_r=0;
    int main_c=3;
    int piece_id;
    int frame_count=0;
    int score=0;
    int total_rows_cleared=0;

    piece_id = rand() % 7 + 1;

    if(piece_id==1){
        copy_piece(main_cell, piece_I);
    }
    if(piece_id==2){
        copy_piece(main_cell, piece_O);
    }
    if(piece_id==3){
        copy_piece(main_cell, piece_T);
    }
    if(piece_id==4){
        copy_piece(main_cell, piece_S);
    }
    if(piece_id==5){
        copy_piece(main_cell, piece_Z);
    }
    if(piece_id==6){
        copy_piece(main_cell, piece_J);
    }
    if(piece_id==7){
        copy_piece(main_cell, piece_L);
    }

    


    draw_board(img,board);
    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
            break;
        }
        // Your game goes here.
        
        frame_count++;
        if(frame_count >= 30){
            if (!check_collision(board, main_cell, main_r + 1, main_c))
            {
                main_r++;
            }
            else{
                lock_piece(board,main_cell,main_r,main_c, piece_id);

                piece_id = rand() % 7 + 1;

                if(piece_id==1){
                    copy_piece(main_cell, piece_I);
                }
                if(piece_id==2){
                    copy_piece(main_cell, piece_O);
                }
                if(piece_id==3){
                    copy_piece(main_cell, piece_T);
                }
                if(piece_id==4){
                    copy_piece(main_cell, piece_S);
                }
                if(piece_id==5){
                    copy_piece(main_cell, piece_Z);
                }
                if(piece_id==6){
                    copy_piece(main_cell, piece_J);
                }
                if(piece_id==7){
                    copy_piece(main_cell, piece_L);
                }

                main_r=0;
                main_c=3;

                int cleared = clear_line(board);

                total_rows_cleared = total_rows_cleared + cleared;

                if(cleared==1){
                    score=score+100;
                }
                else if(cleared==2){
                    score=score+200;
                }
                else if(cleared==3){
                    score=score+300;
                }
                else if(cleared==4){
                    score=score+400;
                }

                if(cleared>0){
                    cout<<"Score: "<<score<<endl;
                    cout<<"Total rows cleared: "<<total_rows_cleared<<endl;
                }

            }
            frame_count = 0;
        }
       

        


        if (check_collision(board, main_cell, main_r, main_c))
        {
            cout << "GAME OVER" << endl;
            close_display();
            break;
        }

        if (is_key_pressed('A'))
        {
            if (!check_collision(board, main_cell, main_r, main_c - 1))
            {
                main_c--;
            }
        }
        if (is_key_pressed('D'))
        {
            if (!check_collision(board, main_cell, main_r, main_c + 1))
            {
                main_c++;
            }
        }
        if (is_key_pressed('S'))
        {
            if (!check_collision(board, main_cell, main_r + 1, main_c))
            {
                main_r++;
            }
        }
        if (is_key_pressed('W'))
        {
            
            rotate_piece(main_cell, board, main_r, main_c);
            
        }

        draw_board(img,board);
        draw_piece(img, main_cell, main_r, main_c, piece_id);

        


    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
