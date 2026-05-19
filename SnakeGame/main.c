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
    int temp[2];
    int head=0;
    int tail=0;
    int incordec=0;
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
            if(changed)
            {
                changed=0;
                if(size==3 && head==0)
                    incordec-=1;
                else if(size==3)
                    incordec+=1;
                temp[0]=snak[head][0]+dir[0];
                temp[1]=snak[head][1]+dir[1];
                head=size-1;
                snak[head][0]=temp[0];
                snak[head][1]=temp[1];
                screen[snak[head][1]][snak[head][0]]='s';
            }
            else
            {
                screen[snak[tail][1]][snak[tail][0]]='g';
                temp[0]=snak[head][0]+dir[0];
                temp[1]=snak[head][1]+dir[1];
                head=tail;
                snak[head][0]=temp[0];
                snak[head][1]=temp[1];
                if(screen[snak[head][1]][snak[head][0]]=='s' || snak[head][0]<0 || snak[head][0]>49 || snak[head][1]<0 || snak[head][1]>19)
                    death=1;
                else
                    screen[snak[head][1]][snak[head][0]]='s';
                if(size==2)
                    --tail;
                if(size>2)
                    tail+=incordec;
                if(tail==-1)
                    tail=size-1;
                else if(tail==size)
                    tail=0;
                if(snak[head][0]==appos[0] && snak[head][1]==appos[1])
                {
                    appos[0]=rand()%50;
                    appos[1]=rand()%20;
                    changed=1;
                    ++size;
                }
            }
            screen[appos[1]][appos[0]]='a';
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
                y=0;
                for(;y<size;y++)
                {
                    screen[snak[y][1]][snak[y][0]]='g';
                    if(!y)
                    {
                        snak[y][0]=24;
                        snak[y][1]=9;
                        screen[snak[y][1]][snak[y][0]]='s';
                    }
                    else
                        snak[y][0]=50;
                }
                size=1;
                head=0;
                tail=0;
                incordec=0;
                screen[appos[1]][appos[0]]='g';
                appos[0]=rand()%50;
                appos[1]=rand()%20;
            }
        }
        system("cls");
    }
    return 0;
}
