
#include <stdio.h>
int main()
{
    int heap[3] = {3, 5, 7};
    int turn = 1;
    int selected, remove;
    int total;
    printf("===== NIM GAME =====\n");
    printf("Take stones from any one pile.\n");
    printf("The player taking the last stone wins!\n");
    do
    {
        total = heap[0] + heap[1] + heap[2];

        printf("\nCurrent piles:\n");
        for (int i = 0; i < 3; i++)
        {
            printf("Pile %d: ", i + 1);
            for (int j = 0; j < heap[i]; j++)
            {
                printf("* ");
            }
            printf("(%d stones)\n", heap[i]);
        }
        printf("\nPlayer %d, choose a pile (1-3): ", turn);
        scanf("%d", &selected);

        if (selected < 1 || selected > 3 || heap[selected - 1] == 0)
        {
            printf("Invalid pile! Choose a non-empty pile.\n");
            continue;
        }
        printf("Enter number of stones to take: ");
        scanf("%d", &remove);
        if (remove < 1 || remove > heap[selected - 1])
        {
            printf("Invalid move! Try again.\n");
            continue;
        }
        heap[selected - 1] -= remove;
        total = heap[0] + heap[1] + heap[2];
        if (total == 0)
        {
            printf("\nCongratulations! Player %d wins!\n", turn);
            break;
        }
        turn = (turn == 1) ? 2 : 1;
    } while (1);
    return 0;
}
