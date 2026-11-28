#include <stdio.h>

#define SIZE 20

int bitArray[SIZE];

// First hash function
int hash1(int key)
{
    return key % SIZE;
}

// Second hash function
int hash2(int key)
{
    return (key / SIZE + key) % SIZE;
}

// Insert an element
void insert(int key)
{
    int h1 = hash1(key);
    int h2 = hash2(key);

    bitArray[h1] = 1;
    bitArray[h2] = 1;

    printf("%d inserted successfully.\n", key);
}

// Search an element
void search(int key)
{
    int h1 = hash1(key);
    int h2 = hash2(key);

    if (bitArray[h1] == 1 && bitArray[h2] == 1)
        printf("%d may be present in the set.\n", key);
    else
        printf("%d is definitely not present.\n", key);
}

// Display bit array
void display()
{
    int i;

    printf("Bloom Filter: ");

    for (i = 0; i < SIZE; i++)
        printf("%d ", bitArray[i]);

    printf("\n");
}

int main()
{
    int choice, key;

    while (1)
    {
        printf("\n--- BLOOM FILTER ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &key);
                insert(key);
                break;

            case 2:
                printf("Enter element to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
