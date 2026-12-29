
#include <stdio.h>
#include "red_black_tree.h"

int main()
{
    tree_t *root;
    int choice, item, result, value;

    initialize_tree(&root);

    while (1)
    {
        printf("\n------ RED BLACK TREE ------\n");
        printf("1. Create a tree\n");
        printf("2. Display\n");
        printf("3. Search a node\n");
        printf("4. Find Maximum node in Tree\n");
        printf("5. Find Minimum node in Tree\n");
        printf("6. Delete a node\n");
        printf("7. Delete Minimum node\n");
        printf("8. Delete Maximum node\n");
        printf("9. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            break;
        }

        switch (choice)
        {
            case 1:
                printf("Enter the element: ");
                if (scanf("%d", &item) != 1)
                {
                    printf("Invalid input\n");
                    return 1;
                }

                result = insert(&root, item);

                if (result == SUCCESS)
                {
                    printf("Element inserted successfully\n");
                }
                else
                {
                    printf("Insertion failed. Duplicate element or memory allocation failure.\n");
                }
                break;

            case 2:
                display(root);
                break;

            case 3:
                printf("Enter the element to search: ");
                if (scanf("%d", &item) != 1)
                {
                    printf("Invalid input\n");
                    return 1;
                }

                if (search(root, item) == SUCCESS)
                {
                    printf("%d is found in the tree\n", item);
                }
                else
                {
                    printf("%d is not found in the tree\n", item);
                }
                break;

            case 4:
                if (find_maximum(&root, &value) == SUCCESS)
                {
                    printf("Maximum element is: %d\n", value);
                }
                else
                {
                    printf("Tree is empty\n");
                }
                break;

            case 5:
                if (find_minimum(&root, &value) == SUCCESS)
                {
                    printf("Minimum element is: %d\n", value);
                }
                else
                {
                    printf("Tree is empty\n");
                }
                break;

            case 6:
                printf("Enter the element to delete: ");
                if (scanf("%d", &item) != 1)
                {
                    printf("Invalid input\n");
                    return 1;
                }

                if (delete(&root, item) == SUCCESS)
                {
                    printf("Element deleted successfully\n");
                }
                else
                {
                    printf("Element not found\n");
                }
                break;

            case 7:
                if (delete_minimum(&root) == SUCCESS)
                {
                    printf("Minimum element deleted successfully\n");
                }
                else
                {
                    printf("Tree is empty\n");
                }
                break;

            case 8:
                if (delete_maximum(&root) == SUCCESS)
                {
                    printf("Maximum element deleted successfully\n");
                }
                else
                {
                    printf("Tree is empty\n");
                }
                break;

            case 9:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
