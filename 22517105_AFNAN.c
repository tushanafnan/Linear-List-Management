#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

void line()
{
    printf("============================================\n");
}

void title()
{
    printf("\n");
    printf("============================================================\n");
    printf("              LINEAR LIST MANAGEMENT SYSTEM\n");
    printf("============================================================\n");

    printf("  Student : AFNAN MD. SULTANUL AREFIN\n");
    printf("  ID      : 22517105\n");
    printf("  School  : Software Engineering, DUT\n");

    printf("------------------------------------------------------------\n");
    printf("  Portfolio : www.tushanafnan.com\n");
    printf("  GitHub    : github.com/tushanafnan\n");
    printf("  Email     : afnan@mail.dlut.edu.cn\n");
    printf("------------------------------------------------------------\n");

    printf("\n");
    printf(">>>>>>>>>>>>>>>>>>> SAMPLE INPUT <<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
    printf("  5\n");
    printf("  1 4 6 9 12\n");
    printf("  4\n");
    printf("  2 3 7 11\n");
    printf("  6\n");
    printf("  15 2 9 4 8 1\n");

    printf("\n");
    printf(">>>>>>>>>>>>>>>>>> EXPECTED OUTPUT <<<<<<<<<<<<<<<<<<<<<<<<<<\n");
    printf("  H->12->9->6->4->1\n");
    printf("  H->2->3->7->11\n");
    printf("  H->1->4->6->9->12\n");
    printf("  H->1->2->3->4->6->7->9->11->12\n");
    printf("  H->1->3->7->9->11\n");
    printf("  H->15->2->9->4->8->1\n");
    printf("  H->15->9->8->4->2->1\n");

    printf("\n");
    printf("============================================================\n");
    printf("  NOTE: Please follow input format carefully.\n");
    printf("============================================================\n\n");

    fflush(stdout);
}

// (1)

struct Node *InsertAtHead()
{
    int n;
    printf("\n[1] Create La (InsertAtHead)\n");
    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1)
        exit(1);

    struct Node *head = (struct Node *)malloc(sizeof(struct Node));
    head->next = NULL;

    printf("Enter %d ascending numbers:\n", n);
    for (int i = 0; i < n; i++)
    {
        int x;
        if (scanf("%d", &x) != 1)
            exit(1);

        struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
        newNode->data = x;
        newNode->next = head->next;
        head->next = newNode;
    }
    return head;
}

// (2)

struct Node *InsertAtTail()
{
    int m;
    printf("\n[2] Create Lb (InsertAtTail)\n");
    printf("Enter number of elements: ");
    if (scanf("%d", &m) != 1)
        exit(1);

    struct Node *head = (struct Node *)malloc(sizeof(struct Node));
    head->next = NULL;
    struct Node *tail = head;

    printf("Enter %d ascending numbers:\n", m);
    for (int i = 0; i < m; i++)
    {
        int x;
        if (scanf("%d", &x) != 1)
            exit(1);

        struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
        newNode->data = x;
        newNode->next = NULL;
        tail->next = newNode;
        tail = newNode;
    }
    return head;
}

// (3)

void ReverseList(struct Node *head)
{
    struct Node *prev = NULL;
    struct Node *curr = head->next;

    while (curr)
    {
        struct Node *nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    head->next = prev;
}

// (4)

struct Node *MergeList(struct Node *La, struct Node *Lb)
{
    struct Node *Lc = (struct Node *)malloc(sizeof(struct Node));
    Lc->next = NULL;

    struct Node *pc = Lc;
    struct Node *pa = La->next;
    struct Node *pb = Lb->next;

    while (pa && pb)
    {
        if (pa->data < pb->data)
        {
            pc->next = pa;
            pc = pa;
            pa = pa->next;
        }
        else if (pa->data > pb->data)
        {
            pc->next = pb;
            pc = pb;
            pb = pb->next;
        }
        else
        {
            pc->next = pa;
            pc = pa;
            pa = pa->next;

            struct Node *temp = pb;
            pb = pb->next;
            free(temp);
        }
    }

    if (pa)
        pc->next = pa;
    else if (pb)
        pc->next = pb;

    return Lc;
}

// (5)

void DelEven(struct Node *head)
{
    struct Node *prev = head;
    struct Node *curr = head->next;

    while (curr)
    {
        if (curr->data % 2 == 0)
        {
            prev->next = curr->next;
            free(curr);
            curr = prev->next;
        }
        else
        {
            prev = curr;
            curr = curr->next;
        }
    }
}

// (6)

void SortList(struct Node *head)
{
    for (struct Node *i = head->next; i != NULL; i = i->next)
    {
        struct Node *maxNode = i;
        for (struct Node *j = i->next; j != NULL; j = j->next)
        {
            if (j->data > maxNode->data)
            {
                maxNode = j;
            }
        }
        int temp = i->data;
        i->data = maxNode->data;
        maxNode->data = temp;
    }
}

// (7)

void PrintList(struct Node *head)
{
    struct Node *p = head->next;
    printf("H->");
    while (p)
    {
        printf("%d", p->data);
        if (p->next)
            printf("->");
        p = p->next;
    }
    printf("\n");
}

int main()
{
    title();

    struct Node *La = InsertAtHead();
    printf("La: ");
    PrintList(La);

    struct Node *Lb = InsertAtTail();
    printf("Lb: ");
    PrintList(Lb);

    printf("\n[3] Reverse La\n");
    ReverseList(La);
    printf("La after reverse: ");
    PrintList(La);

    printf("\n[4] Merge La and Lb\n");
    struct Node *Lc = MergeList(La, Lb);
    printf("Lc: ");
    PrintList(Lc);

    printf("\n[5] Delete even numbers\n");
    DelEven(Lc);
    printf("Lc after deleting even: ");
    PrintList(Lc);

    printf("\n[6] Sort random list\n");
    int k;
    printf("Enter number of elements: ");
    if (scanf("%d", &k) != 1)
        exit(1);

    struct Node *L = (struct Node *)malloc(sizeof(struct Node));
    L->next = NULL;
    struct Node *tail = L;

    printf("Enter %d numbers:\n", k);
    for (int i = 0; i < k; i++)
    {
        int x;
        if (scanf("%d", &x) != 1)
            exit(1);

        struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
        newNode->data = x;
        newNode->next = NULL;
        tail->next = newNode;
        tail = newNode;
    }

    printf("Before sort: ");
    PrintList(L);

    SortList(L);
    printf("After sort (descending): ");
    PrintList(L);

    line();
    printf("Program Finished Successfully\n");
    line();

    return 0;
}