#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Page
{
    char url[51];
    struct Page *prev;
    struct Page *next;
} Page;

Page *current = NULL;

void freeForward(Page *node)
{
    if (node == NULL)
        return;

    Page *temp = node->next;

    while (temp != NULL)
    {
        Page *next = temp->next;
        free(temp);
        temp = next;
    }

    node->next = NULL;
}

void visit(char url[])
{
    if (current != NULL)
        freeForward(current);

    Page *newPage = (Page *)malloc(sizeof(Page));

    strcpy(newPage->url, url);
    newPage->prev = current;
    newPage->next = NULL;

    if (current != NULL)
        current->next = newPage;

    current = newPage;
}

void back()
{
    if (current == NULL || current->prev == NULL)
    {
        printf("NO_BACK\n");
        return;
    }

    current = current->prev;
    printf("%s\n", current->url);
}

void forward()
{
    if (current == NULL || current->next == NULL)
    {
        printf("NO_FORWARD\n");
        return;
    }

    current = current->next;
    printf("%s\n", current->url);
}

void showCurrent()
{
    if (current == NULL)
        printf("NONE\n");
    else
        printf("%s\n", current->url);
}

void freeHistory()
{
    if (current == NULL)
        return;

    while (current->prev != NULL)
        current = current->prev;

    Page *temp = current;

    while (temp != NULL)
    {
        Page *next = temp->next;
        free(temp);
        temp = next;
    }
}

int main()
{
    int q;
    scanf("%d", &q);

    while (q--)
    {
        char command[20];

        scanf("%s", command);

        if (strcmp(command, "VISIT") == 0)
        {
            char url[51];
            scanf("%s", url);
            visit(url);
        }
        else if (strcmp(command, "BACK") == 0)
        {
            back();
        }
        else if (strcmp(command, "FORWARD") == 0)
        {
            forward();
        }
        else if (strcmp(command, "CURRENT") == 0)
        {
            showCurrent();
        }
    }

    freeHistory();

    return 0;
}