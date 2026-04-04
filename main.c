#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <unistd.h>
#include <time.h>


#define pointSize 1
#define startPoint 20

typedef struct elo {
    struct elo* next;
    int x;
    int y;
} elo;

typedef struct head {
    struct elo* first;
    struct elo* last;
    int len;
} head;

elo* simpElo(int x, int y) {
    elo* tmp = (elo*) malloc(sizeof(elo));
    tmp->x = x;
    tmp->y = y;
    tmp->next = NULL;
    return tmp;
}

head* iniChain() {
    head* tmpHead = (head*) malloc(sizeof(head));
    tmpHead->first = NULL;
    tmpHead->last = NULL;
    tmpHead->len = 0;
    return tmpHead;
}

void clearChain(head* chain) {
    if (chain->first) {
        elo* tmp = chain->first;
        elo* tmp2 = tmp->next;
        while (tmp2->next) {
            free(tmp);
            tmp = tmp2;
            tmp2 = tmp2->next;
        }
        free(tmp);
        free(tmp2);
        chain->first = NULL;
        chain->last = NULL;
        chain->len = 0;
    }
}

void addElo(head* chain, int x, int y) {
    elo* tmpElo = (elo*) malloc(sizeof(elo));
    tmpElo->x = x;
    tmpElo->y = y;
    tmpElo->next = NULL;
    if (chain->first == NULL) {
        chain->first = tmpElo;
        chain->last = tmpElo;
        chain->len = 1;
    }
    else {
        elo* tmp = chain->last;
        tmp->next = tmpElo;
        chain->last = tmpElo;
        (chain->len)++;
    }
}
void addFracPoint(head* chain,elo* target) {
    int newX = 0; int newY = 0;
    if (chain->first) {
        newX = (target->x + chain->last->x) / 2;
        newY = (target->y + chain->last->y) / 2;
        addElo(chain,newX,newY);
    }
    else {
        addElo(chain,newX,newY);
    }
}
void addRndFrac(head* chain,head* ABC) {
    if (chain->first && ABC->first) {
        int random_in_range = rand() % ABC->len;
        elo* tmp = ABC->first;
        for (int i=0;i<random_in_range;i++)
            tmp = tmp->next;
        addFracPoint(chain,tmp);
    }
}
void drawPoints(head* chain,Color color) {
    if (chain->first) {
        elo* tmp = chain->first;
        do {
            DrawRectangle(tmp->x,tmp->y,pointSize,pointSize,color);
            tmp = tmp->next;
        }
        while (tmp != NULL);
    }
}

void main() {
    srand(time(NULL) ^ getpid()); 
    clock_t start,end;

    head* ABChain = iniChain(); //chain with target points

    head* points = iniChain(); 
   // addElo(points,200,200);

    InitWindow(1000,1000,"sdfhsdjfh");

    while (!WindowShouldClose()) {
        //start = clock();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) 
            addElo(ABChain,GetMouseX(),GetMouseY());
        else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) 
            addElo(points,GetMouseX(),GetMouseY());
        else if (IsKeyPressed(KEY_R))
            clearChain(points);          
        else if (IsKeyPressed(KEY_T))
            clearChain(ABChain);          
        else if (IsKeyDown(KEY_F))
            addRndFrac(points,ABChain);
        BeginDrawing();
            ClearBackground(BLACK);
            drawPoints(ABChain,RED);
            drawPoints(points,BLUE);
        EndDrawing();
        //end = clock();
        //printf("time %f\n", 1000*((double) (end - start)/CLOCKS_PER_SEC));
    }
    CloseWindow();

}





