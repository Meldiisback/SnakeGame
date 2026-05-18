#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define VK_UP 0x26
#define VK_DOWN	0x28
#define VK_LEFT 0x25
#define VK_RIGHT 0x27
int main()
{
    srand(time(NULL));
    char screen[20][50];
    int y=0;
    int x=0;
    for(;y<20;y++)
    {
        for(;x<50;x++)
        {
            screen[y][x]='g';
        }
        x=0;
    }
    int appos[2]={rand()%50,rand()%20};
    screen[appos[1]][appos[0]]='a';
    int size=1;
    int snak[1000][2];
    snak[0][0]=24;
    snak[0][1]=9;
    y=1;
    for(;y<1000;y++)
        snak[y][0]=50;
    int changed=0;
    int dir[2]={0,0};
    int death=0;
    screen[snak[0][1]][snak[0][0]]='s';
    for(;;)
    {
        if(!death)
        {
            if(GetKeyState(VK_LEFT)<0 && dir[0]==0)
            {
                dir[0]=-1;
                dir[1]=0;
            }
            else if(GetKeyState(VK_RIGHT)<0 && dir[0]==0)
            {
                dir[0]=1;
                dir[1]=0;
            }
            else if(GetKeyState(VK_UP)<0 && dir[1]==0)
            {
                dir[1]=-1;
                dir[0]=0;
            }
            else if(GetKeyState(VK_DOWN)<0 && dir[1]==0)
            {
                dir[1]=1;
                dir[0]=0;
            }
            y=0;
            for(;y<size;y++)
            {
                if(snak[y][0]<50)
                    screen[snak[y][1]][snak[y][0]]='g';
            }
            if(changed)
            {
                changed=0;
                y=size-2;
            }
            else
                y=size-1;
            for(;y>0;y--)
            {
                snak[y][0]=snak[y-1][0];
                snak[y][1]=snak[y-1][1];

            }
            snak[0][0]+=dir[0];
            snak[0][1]+=dir[1];
            y=1;
            for(;y<size;y++)
            {
                if(snak[y][0]==snak[0][0] && snak[y][1]==snak[0][1] && snak[y][0]<50)
                {
                    death=1;
                    break;
                }
                else if(snak[y][0]>49)
                    break;
            }
            if(snak[0][0]==appos[0] && snak[0][1]==appos[1])
            {
                appos[0]=rand()%50;
                appos[1]=rand()%20;
                changed=1;
                ++size;
                snak[size-1][0]=snak[size-2][0];
                snak[size-1][1]=snak[size-2][1];
            }
            if(snak[0][0]<0 || snak[0][0]>49 || snak[0][1]<0 || snak[0][1]>19)
                death=1;
            screen[appos[1]][appos[0]]='a';
            y=0;
            for(;y<size;y++)
                screen[snak[y][1]][snak[y][0]]='s';
            y=0;
            x=0;
            for(;y<20;y++)
            {
                for(;x<50;x++)
                    printf("%c",screen[y][x]);
                printf("\n");
                x=0;
            }
        }
        else
        {
            printf("You Died!\nEnter 0 to again if not, press anything or ignore: ");
            scanf("%d",&death);
            if(!death)
            {
                dir[0]=0;
                dir[1]=0;
                snak[0][0]=24;
                snak[0][1]=9;
                screen[appos[1]][appos[0]]='g';
                appos[0]=rand()%50;
                appos[1]=rand()%20;
                y=1;
                for(;y<size;y++)
                {
                    screen[snak[y][1]][snak[y][0]]='g';
                    snak[y][0]=50;
                }
                size=1;
            }
        }
        system("cls");
    }
    return 0;
}
